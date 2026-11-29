#include "internal.h"

static int is_sys(const char *s, const char *ref) { return vmar_adtr_same(s, ref); }

const char *vmar_adtr_class_name(vmar_adtr_class kind) {
    static const char *names[] = {
        "equivalencia_fuerte", "equivalencia_parcial",
        "equivalencia_parcial_inversa", "complementariedad",
        "no_reducibilidad", "no_reducibilidad_inversa",
        "emergencia_funcional", "relacion_indeterminada"
    };
    return (unsigned)kind < VMAR_ADTR_CLASS_COUNT ? names[kind] : NULL;
}

static vmar_adtr_class classify(const vmar_adtr_row *a, const vmar_adtr_row *b,
                                const char **why) {
    const char *sa = a->fields[1], *sb = b->fields[1];
    if (vmar_adtr_same(sa, sb)) {
        if (vmar_adtr_same(a->fields[3], b->fields[3]) &&
            vmar_adtr_same(a->fields[4], b->fields[4]) &&
            vmar_adtr_same(a->fields[5], b->fields[5])) {
            *why = "La representación conserva sistema, rol, función y naturaleza.";
            return VMAR_ADTR_EQUIVALENCE_STRONG;
        }
        *why = "Las representaciones pertenecen al mismo sistema, pero reorganizan rol, función o naturaleza.";
        return VMAR_ADTR_EQUIVALENCE_PARTIAL;
    }
    if (is_sys(sa, "S_obs") && is_sys(sb, "S_apr")) {
        *why = "El dato observado se transforma en objetivo, entrada o representación de aprendizaje; conserva identidad factual, pero cambia función.";
        return VMAR_ADTR_EQUIVALENCE_PARTIAL;
    }
    if (is_sys(sa, "S_apr") && is_sys(sb, "S_obs")) {
        *why = "La representación de aprendizaje conserva vínculo con el dato observado, pero no reconstruye toda su condición factual.";
        return VMAR_ADTR_EQUIVALENCE_PARTIAL_INVERSE;
    }
    if (is_sys(sa, "S_apr") && is_sys(sb, "S_ctrl")) {
        *why = "La salida o señal de aprendizaje se usa como criterio de control; no sustituye la representación original, sino que la complementa.";
        return VMAR_ADTR_COMPLEMENTARITY;
    }
    if (is_sys(sa, "S_ctrl") && is_sys(sb, "S_apr")) {
        *why = "La señal de control conserva relación con el aprendizaje, pero no reconstruye toda la representación previa.";
        return VMAR_ADTR_EQUIVALENCE_PARTIAL_INVERSE;
    }
    if (is_sys(sa, "S_ctrl") && is_sys(sb, "S_obs")) {
        *why = "La señal de discrepancia conserva vínculo con el dato observado, pero no reconstruye su condición factual completa.";
        return VMAR_ADTR_EQUIVALENCE_PARTIAL_INVERSE;
    }
    if (is_sys(sa, "S_obs") && is_sys(sb, "S_ctrl")) {
        *why = "El dato observado se vincula con una señal de control; ambas representaciones se complementan para evaluar corrección.";
        return VMAR_ADTR_COMPLEMENTARITY;
    }
    if (is_sys(sa, "S_ctrl") && is_sys(sb, "S_learned")) {
        *why = "La señal de control se integra como evidencia aprendida; aparece una función sistémica adicional.";
        return VMAR_ADTR_FUNCTIONAL_EMERGENCE;
    }
    if (is_sys(sa, "S_learned") && is_sys(sb, "S_ctrl")) {
        *why = "La evidencia aprendida no se reduce completamente a la señal de control que la originó.";
        return VMAR_ADTR_NONREDUCIBILITY_INVERSE;
    }
    if (is_sys(sa, "S_apr") && is_sys(sb, "S_learned")) {
        *why = "La representación aprendida se integra como componente evaluable o sistémico; no se reduce completamente al resultado de aprendizaje local.";
        return VMAR_ADTR_NONREDUCIBILITY;
    }
    if (is_sys(sa, "S_learned") && is_sys(sb, "S_apr")) {
        *why = "La estructura aprendida no permite reconstruir completamente la representación local de aprendizaje.";
        return VMAR_ADTR_NONREDUCIBILITY_INVERSE;
    }
    if (is_sys(sa, "S_obs") && is_sys(sb, "S_learned")) {
        *why = "El dato factual se interpreta como evidencia aprendida; la función sistémica no estaba presente en la observación inicial.";
        return VMAR_ADTR_FUNCTIONAL_EMERGENCE;
    }
    if (is_sys(sa, "S_learned") && is_sys(sb, "S_obs")) {
        *why = "La evidencia aprendida conserva vínculo con el dato observado, pero no permite reconstruir toda la condición factual inicial.";
        return VMAR_ADTR_NONREDUCIBILITY_INVERSE;
    }
    *why = "No se cuenta con evidencia suficiente para clasificar la relación.";
    return VMAR_ADTR_INDETERMINATE;
}

vmar_adtr_status vmar_adtr_transform_count(const vmar_adtr_model *m,
                                            const char *point, size_t *count) {
    if (point == NULL || count == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    vmar_adtr_status st = vmar_adtr_require_sealed(m);
    if (st != VMAR_ADTR_OK) return st;
    const size_t n = vmar_adtr_count_rows_for(m, point);
    if (n == 0) return VMAR_ADTR_ERR_NOT_FOUND;
    if (n < 2) return VMAR_ADTR_ERR_INSUFFICIENT;
    if (n > SIZE_MAX / (n - 1)) return VMAR_ADTR_ERR_OVERFLOW;
    *count = n * (n - 1);
    return VMAR_ADTR_OK;
}

vmar_adtr_status vmar_adtr_transform_at(const vmar_adtr_model *m,
                                         const char *point, size_t index,
                                         vmar_adtr_transformation *out) {
    if (out == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    size_t count = 0;
    vmar_adtr_status st = vmar_adtr_transform_count(m, point, &count);
    if (st != VMAR_ADTR_OK) return st;
    if (index >= count) return VMAR_ADTR_ERR_NOT_FOUND;
    const size_t n = vmar_adtr_count_rows_for(m, point);
    const size_t destination = index / (n - 1);
    const size_t offset = index % (n - 1);
    const size_t origin = offset >= destination ? offset + 1 : offset;
    const vmar_adtr_row *a = vmar_adtr_nth_row_for(m, point, origin);
    const vmar_adtr_row *b = vmar_adtr_nth_row_for(m, point, destination);
    const char *reason = NULL;
    const vmar_adtr_class cl = classify(a, b, &reason);
    *out = (vmar_adtr_transformation){origin, destination, cl, reason};
    return VMAR_ADTR_OK;
}
