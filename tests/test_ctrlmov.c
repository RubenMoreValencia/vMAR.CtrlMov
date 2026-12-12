#include "vmar_ctrlmov/ctrlmov.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

static int near(double a, double b, double tol) { return fabs(a - b) <= tol; }

int main(void) {
    {
        const double cr[] = {1.0, 0.0, 0.0, 1.0};
        const double cy[] = {1.0, 0.0, 0.0, 1.0};
        const double r[] = {2.0, 3.0}, y[] = {0.5, 1.0};
        double e[] = {-9.0, -9.0};
        if (vmar_ctrlmov_error_map(2, 2, 2, cr, r, cy, y, e) != VMAR_CTRLMOV_OK ||
            !near(e[0], 1.5, 1e-15) || !near(e[1], 2.0, 1e-15)) return 1;
    }
    {
        const double cr[] = {1.0, 2.0}, cy[] = {1.0, 0.0, 2.0};
        const double r[] = {2.0, 3.0}, y[] = {1.0, 4.0, 2.0};
        double e[1] = {-1.0};
        if (vmar_ctrlmov_error_map(1, 2, 3, cr, r, cy, y, e) !=
              VMAR_CTRLMOV_OK || !near(e[0], 3.0, 1e-15)) return 9;
    }
    {
        const double a[] = {1.0, 0.1, 0.0, 1.0};
        const double b[] = {0.005, 0.1};
        const double q[] = {1.0, 0.0, 0.0, 1.0};
        const double r[] = {1.0};
        double x[4] = {0}, k[2] = {0};
        vmar_ctrlmov_lqr_diagnostics d;
        if (vmar_ctrlmov_lqr_design(VMAR_CTRLMOV_SAMPLED, 2, 1, 4096,
              a, b, q, r, x, k, &d) != VMAR_CTRLMOV_OK ||
            !near(k[0], 0.91707456, 2e-7) || !near(k[1], 1.63559619, 2e-7) ||
            d.stability_margin <= 0.0 || d.normalized_residual > 1e-9) return 5;
    }
    {
        const double kp[] = {2.0}, ki[] = {1.0}, kd[] = {0.0};
        const double ff[] = {0.0}, e[] = {2.0}, lo[] = {-1.0}, hi[] = {1.0};
        double state[] = {0.0, 0.0, 0.0}, raw[1] = {0.0}, applied[1] = {0.0};
        if (vmar_ctrlmov_pid_sampled_step(1, 1, 0.1, 0.2, kp, ki, kd, NULL,
              ff, e, lo, hi, state, raw, applied) != VMAR_CTRLMOV_OK ||
            !near(raw[0], 4.1, 1e-14) || !near(applied[0], 1.0, 1e-15) ||
            !near(state[0], 0.1, 1e-15)) return 2;
    }
    {
        const double kp[] = {0.0}, ki[] = {1.0}, kd[] = {0.0};
        const double kaw[] = {1.0}, ff[] = {3.0}, e[] = {0.0};
        const double lo[] = {-1.0}, hi[] = {1.0};
        double state[] = {0.0, 0.0, 0.0}, raw[1] = {0.0}, applied[1] = {0.0};
        if (vmar_ctrlmov_pid_sampled_step(1, 1, 0.1, 0.2, kp, ki, kd, kaw,
              ff, e, lo, hi, state, raw, applied) != VMAR_CTRLMOV_OK ||
            !near(raw[0], 3.0, 1e-15) || !near(applied[0], 1.0, 1e-15) ||
            !near(state[0], -0.2, 1e-15)) return 10;
    }
    {
        const double kp[] = {1.0}, ki[] = {0.5}, kd[] = {0.25};
        const double ff[] = {0.0}, e[] = {2.0}, edot[] = {1.0};
        const double state[] = {0.5, 0.2};
        const double lo[] = {-100.0}, hi[] = {100.0};
        double zdot[2] = {0}, raw[1] = {0}, u[1] = {0};
        if (vmar_ctrlmov_pid_continuous_field(1, 1, 0.5, kp, ki, kd, NULL,
              ff, e, edot, state, lo, hi, NULL, zdot, raw, u) != VMAR_CTRLMOV_OK ||
            !near(zdot[0], 2.0, 1e-15) || !near(zdot[1], 1.6, 1e-15) ||
            !near(raw[0], 2.30, 1e-15)) return 6;
    }
    {
        double e[] = {3.0, 4.0}, raw[] = {2.0, 0.5}, u[] = {1.0, 0.5};
        vmar_ctrlmov_metrics m = {0};
        if (vmar_ctrlmov_metrics_update(2, 2, 0.25, 0.0, e, raw, u, &m) !=
              VMAR_CTRLMOV_OK || !near(m.elapsed_time, 0.25, 1e-15) ||
            !near(m.error_squared_integral, 6.25, 1e-15) ||
            !near(m.effort_squared_integral, 0.3125, 1e-15) ||
            m.saturated_channels != 1u || m.samples != 1u) return 7;
    }
    {
        const double kp[] = {1.0}, ki[] = {0.0}, kd[] = {0.0};
        const double ff[] = {0.0}, e[] = {1.0};
        double state[] = {0.0, 0.0, 0.0};
        double raw[] = {77.0}, applied[] = {88.0};
        const double before[3] = {0.0, 0.0, 0.0};
        if (vmar_ctrlmov_pid_sampled_step(1, 1, -1.0, 0.2, kp, ki, kd,
              NULL, ff, e, NULL, NULL, state, raw, applied) !=
              VMAR_CTRLMOV_ERR_ARGUMENT || memcmp(state, before, sizeof(before)) != 0 ||
            raw[0] != 77.0 || applied[0] != 88.0) return 8;
    }
    {
        const double a[] = {0.0, 1.0, 0.0, 0.0};
        const double b[] = {0.0, 1.0};
        const double q[] = {1.0, 0.0, 0.0, 1.0};
        const double r[] = {1.0};
        double x[4] = {0}, k[2] = {0};
        vmar_ctrlmov_lqr_diagnostics d;
        if (vmar_ctrlmov_lqr_design(VMAR_CTRLMOV_CONTINUOUS, 2, 1, 4096,
              a, b, q, r, x, k, &d) != VMAR_CTRLMOV_OK ||
            !near(k[0], 1.0, 1e-10) || !near(k[1], sqrt(3.0), 1e-10) ||
            d.stability_margin <= 0.0 || d.normalized_residual > 1e-9) return 3;
    }
    {
        const double k[] = {1.0, 2.0};
        const double x[] = {3.0, 2.0}, xr[] = {1.0, 1.0}, ur[] = {0.5};
        const double lo[] = {-1.0}, hi[] = {1.0};
        double raw[1] = {0}, applied[1] = {0};
        if (vmar_ctrlmov_lqr_apply(2, 1, k, x, xr, ur, lo, hi, raw, applied) !=
            VMAR_CTRLMOV_OK || !near(raw[0], -3.5, 1e-15) ||
            !near(applied[0], -1.0, 1e-15)) return 4;
    }
    puts("vMAR.CtrlMov contract tests: PASS");
    return 0;
}
