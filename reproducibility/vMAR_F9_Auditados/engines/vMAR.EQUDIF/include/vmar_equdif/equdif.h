#ifndef VMAR_EQUDIF_EQUDIF_H
#define VMAR_EQUDIF_EQUDIF_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* EQ-F2 experimental C23 API. The cross-language ABI is planned for EQ-F3. */
#define VMAR_EQUDIF_API_VERSION_MAJOR UINT32_C(0)
#define VMAR_EQUDIF_API_VERSION_MINOR UINT32_C(2)

typedef struct vmar_equdif_problem vmar_equdif_problem;
typedef struct vmar_equdif_trajectory vmar_equdif_trajectory;

typedef enum vmar_equdif_status {
    VMAR_EQUDIF_OK = 0,
    VMAR_EQUDIF_INVALID_INPUT = 1,
    VMAR_EQUDIF_GRAMMAR_ERROR = 2,
    VMAR_EQUDIF_UNSUPPORTED_FAMILY = 3,
    VMAR_EQUDIF_OUT_OF_DOMAIN = 4,
    VMAR_EQUDIF_SINGULAR_COEFFICIENT = 5,
    VMAR_EQUDIF_NONFINITE_VALUE = 6,
    VMAR_EQUDIF_LIMIT_EXCEEDED = 7,
    VMAR_EQUDIF_REFERENCE_MISMATCH = 8,
    VMAR_EQUDIF_ALLOCATION_ERROR = 9
} vmar_equdif_status;

typedef enum vmar_equdif_method {
    VMAR_EQUDIF_EULER_EXPLICIT = 1,
    VMAR_EQUDIF_RK4_CLASSICAL = 2
} vmar_equdif_method;

uint32_t vmar_equdif_api_version(void);
const char *vmar_equdif_status_message(vmar_equdif_status status);

/* All input strings and arrays are borrowed only for the duration of the call.
 * The new problem becomes C-owned and is released with vmar_equdif_problem_free.
 * On failure, *out remains unchanged. The function does not eval user code. */
vmar_equdif_status vmar_equdif_problem_euler(
    const char *equation, double x0, double y0, double x1,
    vmar_equdif_problem **out);

/* conditions: semicolon-separated complete n conditions in canonical R form,
 * e.g. "y(0)=1;y'(0)=-1;y''(0)=1". Source R supports order n=2..12. */
vmar_equdif_status vmar_equdif_problem_order_n(
    const char *equation, const char *conditions, double x1,
    vmar_equdif_problem **out);

/* a(x)y''+b(x)y'+c(x)y=g(x). Optional reference: NULL, exp, sin, reciprocal.
 * The constructor checks coefficient domains and any claimed reference. */
vmar_equdif_status vmar_equdif_problem_editable(
    const char *a, const char *b, const char *c, const char *g,
    double x0, double y0, double dy0, double x1,
    const char *reference, vmar_equdif_problem **out);

void vmar_equdif_problem_free(vmar_equdif_problem *problem);

uint32_t vmar_equdif_problem_dimension(const vmar_equdif_problem *problem);
double vmar_equdif_problem_x0(const vmar_equdif_problem *problem);
double vmar_equdif_problem_x1(const vmar_equdif_problem *problem);
/* Caller supplies length >= dimension; values are copied in original state order. */
vmar_equdif_status vmar_equdif_problem_initial(
    const vmar_equdif_problem *problem, double *out, uint32_t capacity);

/* RK4 is the primary native state integrator. Euler is a deliberately
 * separate, explicit first-order route. steps is an exact step count. */
vmar_equdif_status vmar_equdif_integrate(
    const vmar_equdif_problem *problem, vmar_equdif_method method,
    uint64_t steps, vmar_equdif_trajectory **out);

void vmar_equdif_trajectory_free(vmar_equdif_trajectory *trajectory);
uint64_t vmar_equdif_trajectory_steps(const vmar_equdif_trajectory *trajectory);
uint32_t vmar_equdif_trajectory_dimension(const vmar_equdif_trajectory *trajectory);
uint64_t vmar_equdif_trajectory_field_calls_integration(const vmar_equdif_trajectory *trajectory);
uint64_t vmar_equdif_trajectory_field_calls_reporting(const vmar_equdif_trajectory *trajectory);

/* All state rows are in original order: u1=y, u2=y', ...; no projection reorders
 * the integrated states. The caller owns out and must pass capacity >= dim. */
vmar_equdif_status vmar_equdif_trajectory_state(
    const vmar_equdif_trajectory *trajectory, uint64_t index,
    double *x, double *out, uint32_t capacity);

#ifdef __cplusplus
}
#endif

#endif
