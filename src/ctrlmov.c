#include "vmar_ctrlmov/ctrlmov.h"

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <vmar_numalg/numalg.h>

static int mul_ok(size_t a, size_t b, size_t *out) {
    if (a != 0u && b > SIZE_MAX / a) return 0;
    *out = a * b;
    return 1;
}

static int add_ok(size_t a, size_t b, size_t *out) {
    if (b > SIZE_MAX - a) return 0;
    *out = a + b;
    return 1;
}

static int finite_vec(const double *x, size_t n) {
    if (x == NULL) return 0;
    for (size_t i = 0; i < n; ++i) if (!isfinite(x[i])) return 0;
    return 1;
}

static int bounds_ok(size_t n, const double *lo, const double *hi) {
    if ((lo == NULL) != (hi == NULL)) return 0;
    if (lo == NULL) return 1;
    for (size_t i = 0; i < n; ++i)
        if (!isfinite(lo[i]) || !isfinite(hi[i]) || lo[i] > hi[i]) return 0;
    return 1;
}

static double clip(double x, const double *lo, const double *hi, size_t i) {
    if (lo == NULL) return x;
    if (x < lo[i]) return lo[i];
    if (x > hi[i]) return hi[i];
    return x;
}

vmar_ctrlmov_status vmar_ctrlmov_error_map(
    size_t ne, size_t nr, size_t ny, const double *cr, const double *r,
    const double *cy, const double *y, double *e) {
    size_t nrn, nyn;
    if (ne == 0u || nr == 0u || ny == 0u || cr == NULL || r == NULL ||
        cy == NULL || y == NULL || e == NULL) return VMAR_CTRLMOV_ERR_ARGUMENT;
    if (!mul_ok(ne, nr, &nrn) || !mul_ok(ne, ny, &nyn))
        return VMAR_CTRLMOV_ERR_DIMENSION;
    if (!finite_vec(cr, nrn) || !finite_vec(r, nr) ||
        !finite_vec(cy, nyn) || !finite_vec(y, ny))
        return VMAR_CTRLMOV_ERR_NONFINITE;
    double *tmp = calloc(ne, sizeof(double));
    if (tmp == NULL) return VMAR_CTRLMOV_ERR_MEMORY;
    for (size_t i = 0; i < ne; ++i) {
        for (size_t j = 0; j < nr; ++j) tmp[i] += cr[i * nr + j] * r[j];
        for (size_t j = 0; j < ny; ++j) tmp[i] -= cy[i * ny + j] * y[j];
        if (!isfinite(tmp[i])) { free(tmp); return VMAR_CTRLMOV_ERR_NUMERICAL; }
    }
    memcpy(e, tmp, ne * sizeof(double));
    free(tmp);
    return VMAR_CTRLMOV_OK;
}

vmar_ctrlmov_status vmar_ctrlmov_pid_sampled_state_size(size_t ne, size_t *nc) {
    if (ne == 0u || nc == NULL) return VMAR_CTRLMOV_ERR_ARGUMENT;
    if (ne > SIZE_MAX / 3u) return VMAR_CTRLMOV_ERR_DIMENSION;
    *nc = 3u * ne;
    return VMAR_CTRLMOV_OK;
}

vmar_ctrlmov_status vmar_ctrlmov_pid_sampled_step(
    size_t nu, size_t ne, double dt, double tf, const double *kp,
    const double *ki, const double *kd, const double *kaw,
    const double *ff, const double *e, const double *lo, const double *hi,
    double *state, double *u_raw, double *u) {
    size_t g, aw, nc;
    if (nu == 0u || ne == 0u || !isfinite(dt) || dt <= 0.0 ||
        !isfinite(tf) || tf <= 0.0 || kp == NULL || ki == NULL || kd == NULL ||
        ff == NULL || e == NULL || state == NULL || u_raw == NULL || u == NULL)
        return VMAR_CTRLMOV_ERR_ARGUMENT;
    if (!mul_ok(nu, ne, &g) || !mul_ok(ne, nu, &aw) || ne > SIZE_MAX / 3u)
        return VMAR_CTRLMOV_ERR_DIMENSION;
    nc = 3u * ne;
    if (!bounds_ok(nu, lo, hi)) return VMAR_CTRLMOV_ERR_ARGUMENT;
    if (!finite_vec(kp, g) || !finite_vec(ki, g) || !finite_vec(kd, g) ||
        !finite_vec(ff, nu) || !finite_vec(e, ne) ||
        !finite_vec(state, nc) || (kaw != NULL && !finite_vec(kaw, aw)))
        return VMAR_CTRLMOV_ERR_NONFINITE;
    if (nu > (SIZE_MAX - nc) / 2u) return VMAR_CTRLMOV_ERR_DIMENSION;
    double *next = calloc(nc + 2u * nu, sizeof(double));
    if (next == NULL) return VMAR_CTRLMOV_ERR_MEMORY;
    double *i_next = next;
    double *e_next = next + ne;
    double *d_next = next + 2u * ne;
    double *raw_next = next + nc;
    double *applied_next = raw_next + nu;
    const double *i_old = state;
    const double *e_old = state + ne;
    const double *d_old = state + 2u * ne;
    for (size_t j = 0; j < ne; ++j) {
        i_next[j] = i_old[j] + 0.5 * dt * (e_old[j] + e[j]);
        e_next[j] = e[j];
        double alpha = -expm1(-dt / tf);
        d_next[j] = d_old[j] + alpha * (e[j] - d_old[j]);
    }
    for (size_t i = 0; i < nu; ++i) {
        double v = ff[i];
        for (size_t j = 0; j < ne; ++j)
            v += kp[i * ne + j] * e[j] + ki[i * ne + j] * i_next[j] +
                 kd[i * ne + j] * d_next[j];
        raw_next[i] = v;
        applied_next[i] = clip(v, lo, hi, i);
        if (!isfinite(v)) { free(next); return VMAR_CTRLMOV_ERR_NUMERICAL; }
    }
    if (kaw != NULL) {
        for (size_t j = 0; j < ne; ++j)
            for (size_t i = 0; i < nu; ++i)
                i_next[j] += dt * kaw[j * nu + i] * (applied_next[i] - raw_next[i]);
    }
    if (!finite_vec(i_next, ne) || !finite_vec(d_next, ne)) {
        free(next); return VMAR_CTRLMOV_ERR_NUMERICAL;
    }
    memcpy(state, i_next, ne * sizeof(double));
    memcpy(state + ne, e_next, ne * sizeof(double));
    memcpy(state + 2u * ne, d_next, ne * sizeof(double));
    memcpy(u_raw, raw_next, nu * sizeof(double));
    memcpy(u, applied_next, nu * sizeof(double));
    free(next);
    return VMAR_CTRLMOV_OK;
}

vmar_ctrlmov_status vmar_ctrlmov_pid_continuous_field(
    size_t nu, size_t ne, double tf, const double *kp, const double *ki,
    const double *kd, const double *kaw, const double *ff, const double *e,
    const double *edot, const double *state, const double *lo, const double *hi,
    const double *u_applied, double *state_rate, double *u_raw, double *u) {
    size_t g, aw;
    if (nu == 0u || ne == 0u || !isfinite(tf) || tf <= 0.0 || kp == NULL ||
        ki == NULL || kd == NULL || ff == NULL || e == NULL || edot == NULL ||
        state == NULL || state_rate == NULL || u_raw == NULL || u == NULL)
        return VMAR_CTRLMOV_ERR_ARGUMENT;
    if (!mul_ok(nu, ne, &g) || !mul_ok(ne, nu, &aw) || ne > SIZE_MAX / 2u)
        return VMAR_CTRLMOV_ERR_DIMENSION;
    if (!bounds_ok(nu, lo, hi)) return VMAR_CTRLMOV_ERR_ARGUMENT;
    if (!finite_vec(kp, g) || !finite_vec(ki, g) || !finite_vec(kd, g) ||
        !finite_vec(ff, nu) || !finite_vec(e, ne) || !finite_vec(edot, ne) ||
        !finite_vec(state, 2u * ne) || (kaw != NULL && !finite_vec(kaw, aw)) ||
        (u_applied != NULL && !finite_vec(u_applied, nu)))
        return VMAR_CTRLMOV_ERR_NONFINITE;
    if (nu > (SIZE_MAX - 2u * ne) / 2u) return VMAR_CTRLMOV_ERR_DIMENSION;
    double *tmp = calloc(2u * ne + 2u * nu, sizeof(double));
    if (tmp == NULL) return VMAR_CTRLMOV_ERR_MEMORY;
    double *zdot = tmp;
    double *raw = zdot + 2u * ne;
    double *applied = raw + nu;
    const double *integral = state;
    const double *dstate = state + ne;
    for (size_t j = 0; j < ne; ++j) {
        zdot[j] = e[j];
        zdot[ne + j] = (edot[j] - dstate[j]) / tf;
    }
    for (size_t i = 0; i < nu; ++i) {
        double v = ff[i];
        for (size_t j = 0; j < ne; ++j)
            v += kp[i * ne + j] * e[j] + ki[i * ne + j] * integral[j] +
                 kd[i * ne + j] * dstate[j];
        raw[i] = v;
        applied[i] = clip(v, lo, hi, i);
        if (!isfinite(v)) { free(tmp); return VMAR_CTRLMOV_ERR_NUMERICAL; }
    }
    if (kaw != NULL && u_applied != NULL)
        for (size_t j = 0; j < ne; ++j)
            for (size_t i = 0; i < nu; ++i)
                zdot[j] += kaw[j * nu + i] * (u_applied[i] - raw[i]);
    if (!finite_vec(zdot, 2u * ne)) { free(tmp); return VMAR_CTRLMOV_ERR_NUMERICAL; }
    memcpy(state_rate, zdot, 2u * ne * sizeof(double));
    memcpy(u_raw, raw, nu * sizeof(double));
    memcpy(u, applied, nu * sizeof(double));
    free(tmp);
    return VMAR_CTRLMOV_OK;
}

vmar_ctrlmov_status vmar_ctrlmov_metrics_update(
    size_t ne, size_t nu, double dt, double sat_tol, const double *e,
    const double *u_raw, const double *u, vmar_ctrlmov_metrics *metrics) {
    if (ne == 0u || nu == 0u || !isfinite(dt) || dt <= 0.0 ||
        !isfinite(sat_tol) || sat_tol < 0.0 || e == NULL || u_raw == NULL ||
        u == NULL || metrics == NULL)
        return VMAR_CTRLMOV_ERR_ARGUMENT;
    if (!finite_vec(e, ne) || !finite_vec(u_raw, nu) || !finite_vec(u, nu) ||
        !isfinite(metrics->elapsed_time) ||
        !isfinite(metrics->error_squared_integral) ||
        !isfinite(metrics->effort_squared_integral) ||
        !isfinite(metrics->max_error_norm) || !isfinite(metrics->max_effort_norm))
        return VMAR_CTRLMOV_ERR_NONFINITE;
    double en2 = 0.0, un2 = 0.0;
    size_t saturated = 0u;
    for (size_t i = 0; i < ne; ++i) en2 += e[i] * e[i];
    for (size_t i = 0; i < nu; ++i) {
        un2 += u[i] * u[i];
        if (fabs(u_raw[i] - u[i]) > sat_tol) ++saturated;
    }
    double elapsed = metrics->elapsed_time + dt;
    double eint = metrics->error_squared_integral + dt * en2;
    double uint = metrics->effort_squared_integral + dt * un2;
    double en = sqrt(en2), un = sqrt(un2);
    if (!isfinite(elapsed) || !isfinite(eint) || !isfinite(uint) ||
        !isfinite(en) || !isfinite(un) ||
        saturated > SIZE_MAX - metrics->saturated_channels ||
        metrics->samples == SIZE_MAX)
        return VMAR_CTRLMOV_ERR_NUMERICAL;
    metrics->elapsed_time = elapsed;
    metrics->error_squared_integral = eint;
    metrics->effort_squared_integral = uint;
    if (en > metrics->max_error_norm) metrics->max_error_norm = en;
    if (un > metrics->max_effort_norm) metrics->max_effort_norm = un;
    metrics->saturated_channels += saturated;
    metrics->samples += 1u;
    return VMAR_CTRLMOV_OK;
}

vmar_ctrlmov_status vmar_ctrlmov_lqr_design(
    vmar_ctrlmov_time_mode mode, size_t n, size_t m, size_t budget,
    const double *a, const double *b, const double *q, const double *r,
    double *x, double *k, vmar_ctrlmov_lqr_diagnostics *diag) {
    size_t nn, nm, mm, ni, no, diag_start, twice_nn, temp, sizes[4];
    if ((mode != VMAR_CTRLMOV_CONTINUOUS && mode != VMAR_CTRLMOV_SAMPLED) ||
        n == 0u || m == 0u || budget == 0u || a == NULL || b == NULL ||
        q == NULL || r == NULL || x == NULL || k == NULL || diag == NULL)
        return VMAR_CTRLMOV_ERR_ARGUMENT;
    if (!mul_ok(n, n, &nn) || !mul_ok(n, m, &nm) || !mul_ok(m, m, &mm))
        return VMAR_CTRLMOV_ERR_DIMENSION;
    if (!mul_ok(2u, nn, &twice_nn) || !add_ok(twice_nn, nm, &temp) ||
        !add_ok(temp, mm, &ni) || !add_ok(nn, nm, &diag_start) ||
        !add_ok(diag_start, 6u, &no))
        return VMAR_CTRLMOV_ERR_DIMENSION;
    if (!finite_vec(a, nn) || !finite_vec(b, nm) || !finite_vec(q, nn) ||
        !finite_vec(r, mm)) return VMAR_CTRLMOV_ERR_NONFINITE;
    vmar_nah_op op = mode == VMAR_CTRLMOV_CONTINUOUS ? VMAR_NAH_CARE : VMAR_NAH_DARE;
    if (vmar_nah_layout(op, n, m, sizes) != VMAR_NA_OK || sizes[0] != ni || sizes[1] != no)
        return VMAR_CTRLMOV_ERR_SOLVER;
    double *input = calloc(ni, sizeof(double));
    double *output = calloc(no, sizeof(double));
    double *work = calloc(sizes[2], sizeof(double));
    size_t *iwork = calloc(sizes[3], sizeof(size_t));
    if (input == NULL || output == NULL || (sizes[2] && work == NULL) ||
        (sizes[3] && iwork == NULL)) {
        free(input); free(output); free(work); free(iwork);
        return VMAR_CTRLMOV_ERR_MEMORY;
    }
    memcpy(input, a, nn * sizeof(double));
    memcpy(input + nn, b, nm * sizeof(double));
    memcpy(input + nn + nm, q, nn * sizeof(double));
    memcpy(input + 2u * nn + nm, r, mm * sizeof(double));
    vmar_na_work w = {{work, sizes[2]}, iwork, sizes[3]};
    vmar_na_status ns = vmar_nah_run(op, n, m, budget, input, ni, output, no, w);
    if (ns != VMAR_NA_OK) {
        free(input); free(output); free(work); free(iwork);
        if (ns == VMAR_NA_ERR_NO_CONVERGENCE) return VMAR_CTRLMOV_ERR_NO_CONVERGENCE;
        if (ns == VMAR_NA_ERR_NONFINITE) return VMAR_CTRLMOV_ERR_NONFINITE;
        if (ns == VMAR_NA_ERR_DIMENSION) return VMAR_CTRLMOV_ERR_DIMENSION;
        return VMAR_CTRLMOV_ERR_SOLVER;
    }
    if (!finite_vec(output, no)) {
        free(input); free(output); free(work); free(iwork);
        return VMAR_CTRLMOV_ERR_NUMERICAL;
    }
    memcpy(x, output, nn * sizeof(double));
    memcpy(k, output + nn, nm * sizeof(double));
    diag->iterations = output[diag_start];
    diag->squarings = output[diag_start + 1u];
    diag->normalized_residual = output[diag_start + 2u];
    diag->orthogonality_error = output[diag_start + 3u];
    diag->local_pivot_ratio = output[diag_start + 4u];
    diag->stability_margin = output[diag_start + 5u];
    free(input); free(output); free(work); free(iwork);
    return VMAR_CTRLMOV_OK;
}

vmar_ctrlmov_status vmar_ctrlmov_lqr_apply(
    size_t n, size_t m, const double *k, const double *x,
    const double *xr, const double *ur, const double *lo, const double *hi,
    double *u_raw, double *u) {
    size_t mn;
    if (n == 0u || m == 0u || k == NULL || x == NULL || xr == NULL ||
        ur == NULL || u_raw == NULL || u == NULL)
        return VMAR_CTRLMOV_ERR_ARGUMENT;
    if (!mul_ok(m, n, &mn)) return VMAR_CTRLMOV_ERR_DIMENSION;
    if (!bounds_ok(m, lo, hi)) return VMAR_CTRLMOV_ERR_ARGUMENT;
    if (!finite_vec(k, mn) || !finite_vec(x, n) || !finite_vec(xr, n) ||
        !finite_vec(ur, m)) return VMAR_CTRLMOV_ERR_NONFINITE;
    if (m > SIZE_MAX / 2u) return VMAR_CTRLMOV_ERR_DIMENSION;
    double *tmp = calloc(2u * m, sizeof(double));
    if (tmp == NULL) return VMAR_CTRLMOV_ERR_MEMORY;
    double *raw = tmp;
    double *applied = tmp + m;
    for (size_t i = 0; i < m; ++i) {
        double value = ur[i];
        for (size_t j = 0; j < n; ++j)
            value -= k[i * n + j] * (x[j] - xr[j]);
        if (!isfinite(value)) { free(tmp); return VMAR_CTRLMOV_ERR_NUMERICAL; }
        raw[i] = value;
        applied[i] = clip(value, lo, hi, i);
    }
    memcpy(u_raw, raw, m * sizeof(double));
    memcpy(u, applied, m * sizeof(double));
    free(tmp);
    return VMAR_CTRLMOV_OK;
}
