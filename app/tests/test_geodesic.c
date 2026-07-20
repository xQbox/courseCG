/* Тесты геодезического ядра и схем интегрирования (inc/geodesic.h). */
#include "test_util.h"
#include "metric.h"
#include "geodesic.h"

/* удельный момент импульса L = r^2 sin^2(theta) * dphi — точный интеграл движения */
static double ang_momentum(geo_state_t s)
{
    double st = sin(s.theta);
    return s.r * s.r * st * st * s.dphi;
}

/* относительный дрейф L после интегрирования луча, пролетающего мимо ЧД */
static double L_drift(integ_scheme_t scheme)
{
    vec3_t o = { 20.0, 0.0, 8.0 };
    vec3_t d = norm((vec3_t){ -1.0, 0.2, 0.0 });   /* мимо ЧД, с моментом импульса */
    double E;
    geo_state_t s = init_ray((ray_t){ o, d }, &E);
    double L0 = ang_momentum(s);

    for (int i = 0; i < 600; i++) {
        if (s.r < 3.0 || s.r > 45.0) break;
        s = integ_step(s, E, 0.05, scheme);
    }
    return fabs(ang_momentum(s) - L0) / fabs(L0);
}

void test_geodesic_run(void)
{
    /* первые три компоненты правых частей = скорости */
    geo_state_t s = { 10.0, 1.2, 0.3, -0.5, 0.01, 0.02 };
    geo_state_t f = geodesic_rhs(s, 1.0);
    CHECK_DBL(f.r, s.dr);
    CHECK_DBL(f.theta, s.dtheta);
    CHECK_DBL(f.phi, s.dphi);

    /* сохранение момента импульса вдоль геодезики для трёх схем */
    double d_rk2 = L_drift(SCHEME_RK2);
    double d_rk4 = L_drift(SCHEME_RK4);
    double d_ros = L_drift(SCHEME_ROSENBROCK);

    CHECK_TRUE(isfinite(d_rk2) && isfinite(d_rk4) && isfinite(d_ros));
    CHECK_TRUE(d_rk4 < 1e-4);          /* RK4 хорошо сохраняет L */
    CHECK_TRUE(d_rk2 < 1e-1);          /* RK2 — хуже, но в пределах */
    CHECK_TRUE(d_rk4 <= d_rk2);        /* RK4 точнее RK2 (выше порядок) */
}
