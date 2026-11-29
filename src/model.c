#include "internal.h"

#include <stdlib.h>

static int nonempty(const char *s) { return s != NULL && s[0] != '\0'; }

static char *copy_text(const char *s) {
    if (s == NULL) s = "";
    const size_t n = strlen(s);
    if (n == SIZE_MAX) return NULL;
    char *result = malloc(n + 1);
    if (result != NULL) memcpy(result, s, n + 1);
    return result;
}

const char *vmar_adtr_status_message(vmar_adtr_status status) {
    switch (status) {
        case VMAR_ADTR_OK: return "ok";
        case VMAR_ADTR_ERR_ARGUMENT: return "invalid argument";
        case VMAR_ADTR_ERR_MEMORY: return "allocation failed";
        case VMAR_ADTR_ERR_OVERFLOW: return "size overflow";
        case VMAR_ADTR_ERR_STATE: return "invalid model state";
        case VMAR_ADTR_ERR_NOT_FOUND: return "not found";
        case VMAR_ADTR_ERR_INSUFFICIENT: return "insufficient referential evidence";
        case VMAR_ADTR_ERR_NUMERIC: return "invalid numeric configuration";
        default: return "unknown status";
    }
}

const char *vmar_adtr_profile(void) { return VMAR_ADTR_PROFILE_LEGACY; }

vmar_adtr_status vmar_adtr_model_create(vmar_adtr_model **out) {
    if (out == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    vmar_adtr_model *m = calloc(1, sizeof(*m));
    if (m == NULL) return VMAR_ADTR_ERR_MEMORY;
    *out = m;
    return VMAR_ADTR_OK;
}

void vmar_adtr_model_release(vmar_adtr_model *m) {
    if (m == NULL) return;
    for (size_t i = 0; i < m->length; ++i)
        for (size_t j = 0; j < 8; ++j) free(m->rows[i].fields[j]);
    free(m->rows);
    free(m);
}

vmar_adtr_status vmar_adtr_model_append(vmar_adtr_model *m,
                                        const vmar_adtr_projection *v) {
    if (m == NULL || v == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    if (m->sealed) return VMAR_ADTR_ERR_STATE;
    const char *const src[8] = {
        v->point, v->system, v->representation, v->role, v->function,
        v->nature, v->source, v->observation
    };
    for (size_t i = 0; i < 6; ++i)
        if (!nonempty(src[i])) return VMAR_ADTR_ERR_ARGUMENT;

    vmar_adtr_row next = {{0}};
    for (size_t i = 0; i < 8; ++i) {
        next.fields[i] = copy_text(src[i]);
        if (next.fields[i] == NULL) {
            for (size_t j = 0; j <= i; ++j) free(next.fields[j]);
            return VMAR_ADTR_ERR_MEMORY;
        }
    }
    if (m->length == m->capacity) {
        if (m->length == SIZE_MAX || m->capacity > SIZE_MAX / 2 ||
            (m->capacity != 0 && m->capacity > SIZE_MAX / (2 * sizeof(*m->rows)))) {
            for (size_t i = 0; i < 8; ++i) free(next.fields[i]);
            return VMAR_ADTR_ERR_OVERFLOW;
        }
        const size_t new_capacity = m->capacity == 0 ? 8 : m->capacity * 2;
        if (new_capacity > SIZE_MAX / sizeof(*m->rows)) {
            for (size_t i = 0; i < 8; ++i) free(next.fields[i]);
            return VMAR_ADTR_ERR_OVERFLOW;
        }
        vmar_adtr_row *next_rows = realloc(m->rows, new_capacity * sizeof(*m->rows));
        if (next_rows == NULL) {
            for (size_t i = 0; i < 8; ++i) free(next.fields[i]);
            return VMAR_ADTR_ERR_MEMORY;
        }
        m->rows = next_rows;
        m->capacity = new_capacity;
    }
    m->rows[m->length++] = next;
    return VMAR_ADTR_OK;
}

vmar_adtr_status vmar_adtr_model_seal(vmar_adtr_model *m) {
    if (m == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    if (m->sealed) return VMAR_ADTR_ERR_STATE;
    if (m->length == 0) return VMAR_ADTR_ERR_INSUFFICIENT;
    m->sealed = 1;
    return VMAR_ADTR_OK;
}

vmar_adtr_status vmar_adtr_projection_count(const vmar_adtr_model *m,
                                            size_t *count) {
    if (count == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    vmar_adtr_status st = vmar_adtr_require_sealed(m);
    if (st == VMAR_ADTR_OK) *count = m->length;
    return st;
}

vmar_adtr_status vmar_adtr_projection_get(const vmar_adtr_model *m,
                                          size_t index, vmar_adtr_projection *out) {
    if (out == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    vmar_adtr_status st = vmar_adtr_require_sealed(m);
    if (st != VMAR_ADTR_OK) return st;
    if (index >= m->length) return VMAR_ADTR_ERR_NOT_FOUND;
    const vmar_adtr_row *r = &m->rows[index];
    *out = (vmar_adtr_projection){
        r->fields[0], r->fields[1], r->fields[2], r->fields[3],
        r->fields[4], r->fields[5], r->fields[6], r->fields[7]
    };
    return VMAR_ADTR_OK;
}

size_t vmar_adtr_count_rows_for(const vmar_adtr_model *m, const char *point) {
    size_t n = 0;
    for (size_t i = 0; i < m->length; ++i)
        if (vmar_adtr_same(m->rows[i].fields[0], point)) ++n;
    return n;
}

const vmar_adtr_row *vmar_adtr_nth_row_for(const vmar_adtr_model *m,
                                          const char *point, size_t index) {
    for (size_t i = 0; i < m->length; ++i) {
        if (vmar_adtr_same(m->rows[i].fields[0], point)) {
            if (index == 0) return &m->rows[i];
            --index;
        }
    }
    return NULL;
}

size_t vmar_adtr_unique_points(const vmar_adtr_model *m) {
    size_t n = 0;
    for (size_t i = 0; i < m->length; ++i) {
        size_t j = 0;
        for (; j < i; ++j)
            if (vmar_adtr_same(m->rows[j].fields[0], m->rows[i].fields[0])) break;
        if (j == i) ++n;
    }
    return n;
}

const char *vmar_adtr_nth_point(const vmar_adtr_model *m, size_t index) {
    for (size_t i = 0; i < m->length; ++i) {
        size_t j = 0;
        for (; j < i; ++j)
            if (vmar_adtr_same(m->rows[j].fields[0], m->rows[i].fields[0])) break;
        if (j == i) {
            if (index == 0) return m->rows[i].fields[0];
            --index;
        }
    }
    return NULL;
}

vmar_adtr_status vmar_adtr_point_count(const vmar_adtr_model *m, size_t *count) {
    if (count == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    vmar_adtr_status st = vmar_adtr_require_sealed(m);
    if (st == VMAR_ADTR_OK) *count = vmar_adtr_unique_points(m);
    return st;
}

vmar_adtr_status vmar_adtr_point_at(const vmar_adtr_model *m, size_t index,
                                    const char **point) {
    if (point == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    vmar_adtr_status st = vmar_adtr_require_sealed(m);
    if (st != VMAR_ADTR_OK) return st;
    const char *found = vmar_adtr_nth_point(m, index);
    if (found == NULL) return VMAR_ADTR_ERR_NOT_FOUND;
    *point = found;
    return VMAR_ADTR_OK;
}
