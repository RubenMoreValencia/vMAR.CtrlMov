#ifndef VMAR_CTRLMOV_CTRLMOV_H
#define VMAR_CTRLMOV_CTRLMOV_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    VMAR_CTRLMOV_OK = 0,
    VMAR_CTRLMOV_ERR_ARGUMENT = 1,
    VMAR_CTRLMOV_ERR_DIMENSION = 2,
    VMAR_CTRLMOV_ERR_NONFINITE = 3,
    VMAR_CTRLMOV_ERR_MEMORY = 4,
    VMAR_CTRLMOV_ERR_NUMERICAL = 5,
    VMAR_CTRLMOV_ERR_SOLVER = 6,
    VMAR_CTRLMOV_ERR_NO_CONVERGENCE = 7
} vmar_ctrlmov_status;

typedef enum {
    VMAR_CTRLMOV_CONTINUOUS = 0,
    VMAR_CTRLMOV_SAMPLED = 1
} vmar_ctrlmov_time_mode;

typedef struct {
    size_t nx;
    size_t nu;
    size_t ny;
    size_t nr;
    size_t nc;
    size_t ne;
} vmar_ctrlmov_dimensions;

typedef struct {
    double iterations;
    double squarings;
    double normalized_residual;
    double orthogonality_error;
    double local_pivot_ratio;
    double stability_margin;
} vmar_ctrlmov_lqr_diagnostics;

typedef struct {
    double elapsed_time;
    double error_squared_integral;
    double effort_squared_integral;
    double max_error_norm;
    double max_effort_norm;
    size_t saturated_channels;
    size_t samples;
} vmar_ctrlmov_metrics;

/* Row-major error map: e = Cr*r - Cy*y. Arrays are caller-owned and non-overlapping. */
vmar_ctrlmov_status vmar_ctrlmov_error_map(
    size_t ne, size_t nr, size_t ny,
    const double *cr, const double *r,
    const double *cy, const double *y,
    double *e);

/* The sampled PID state is [integral(ne), previous_error(ne), derivative(ne)]. */
vmar_ctrlmov_status vmar_ctrlmov_pid_sampled_state_size(size_t ne, size_t *nc);

/*
 * One explicit sampled update. Kp, Ki, Kd are nu-by-ne row-major matrices.
 * Kaw is optional (ne-by-nu) back-calculation; bounds are either both NULL
 * or both nu-vectors. On failure, state and outputs are unchanged.
 */
vmar_ctrlmov_status vmar_ctrlmov_pid_sampled_step(
    size_t nu, size_t ne, double dt, double derivative_filter_time,
    const double *kp, const double *ki, const double *kd,
    const double *kaw, const double *feedforward, const double *error,
    const double *lower, const double *upper,
    double *state, double *u_unsaturated, double *u_applied);

/*
 * Continuous controller field. State is [integral(ne), filtered_error_rate(ne)].
 * Returns controller-state derivative and saturated/unsaturated control.
 * The caller composes this field with the plant and passes the augmented field
 * to vMAR's integrator; CtrlMov does not integrate the plant or controller.
 */
vmar_ctrlmov_status vmar_ctrlmov_pid_continuous_field(
    size_t nu, size_t ne, double derivative_filter_time,
    const double *kp, const double *ki, const double *kd,
    const double *kaw, const double *feedforward,
    const double *error, const double *error_rate,
    const double *state, const double *lower, const double *upper,
    const double *u_applied,
    double *state_rate, double *u_unsaturated, double *u_command);

/*
 * LQR design delegates CARE/DARE to the pinned NumAlg NA-H04 candidate.
 * A(n,n), B(n,m), Q(n,n), R(m,m) and outputs X(n,n), K(m,n) are row-major.
 * The control convention is u = -K(x-x_ref) + u_ref.
 */
vmar_ctrlmov_status vmar_ctrlmov_lqr_design(
    vmar_ctrlmov_time_mode mode, size_t n, size_t m, size_t iteration_budget,
    const double *a, const double *b, const double *q, const double *r,
    double *x_riccati, double *k, vmar_ctrlmov_lqr_diagnostics *diagnostics);

/* Apply a designed gain with optional componentwise actuator bounds. */
vmar_ctrlmov_status vmar_ctrlmov_lqr_apply(
    size_t n, size_t m, const double *k, const double *x,
    const double *x_reference, const double *u_reference,
    const double *lower, const double *upper,
    double *u_unsaturated, double *u_applied);

/* Accumulate time-weighted tracking and effort diagnostics for one sample. */
vmar_ctrlmov_status vmar_ctrlmov_metrics_update(
    size_t ne, size_t nu, double dt, double saturation_tolerance,
    const double *error, const double *u_unsaturated, const double *u_applied,
    vmar_ctrlmov_metrics *metrics);

#ifdef __cplusplus
}
#endif
#endif
