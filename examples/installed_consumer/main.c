#include <vmar_ctrlmov/ctrlmov.h>

#include <math.h>
#include <stdio.h>

int main(void) {
    const double a[] = {0.0, 1.0, 0.0, 0.0};
    const double b[] = {0.0, 1.0};
    const double q[] = {1.0, 0.0, 0.0, 1.0};
    const double r[] = {1.0};
    double x[4] = {0.0};
    double k[2] = {0.0};
    vmar_ctrlmov_lqr_diagnostics d;
    vmar_ctrlmov_status s = vmar_ctrlmov_lqr_design(
        VMAR_CTRLMOV_CONTINUOUS, 2u, 1u, 4096u,
        a, b, q, r, x, k, &d);
    if (s != VMAR_CTRLMOV_OK) return (int)s;
    printf("installed CtrlMov consumer PASS; K=[%.12g, %.12g], margin=%.12g\n",
           k[0], k[1], d.stability_margin);
    return !(fabs(k[0] - 1.0) < 1e-9 && fabs(k[1] - sqrt(3.0)) < 1e-9 &&
             d.stability_margin > 0.0);
}
