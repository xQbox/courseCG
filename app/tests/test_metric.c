/* Тесты метрики и инициализации луча (inc/metric.h). */
#include "test_util.h"
#include "metric.h"

void test_metric_run(void)
{
    /* round-trip: декарт -> сфера -> декарт */
    vec3_t p = { 3.0, 4.0, 5.0 };
    double r, th, ph;
    to_spherical(p, &r, &th, &ph);
    CHECK_NEAR(r, len(p), 1e-9);
    CHECK_VEC(to_cartesian(r, th, ph), 3.0, 4.0, 5.0);

    /* f(r) = 1 - r_s/r */
    CHECK_DBL(f_metric(2.0), 1.0 - RS / 2.0);
    CHECK_DBL(f_metric(RS), 0.0);                 /* на горизонте f = 0 */

    /* init_ray: корректный r, энергия E > 0 и конечна */
    vec3_t o = { 10.0, 2.0, 14.0 };
    vec3_t d = norm(scale(o, -1.0));              /* луч к центру */
    ray_t ray = { o, d };
    double E;
    geo_state_t s = init_ray(ray, &E);
    CHECK_NEAR(s.r, len(o), 1e-9);
    CHECK_TRUE(E > 0.0 && isfinite(E));
    CHECK_TRUE(isfinite(s.dr) && isfinite(s.dtheta) && isfinite(s.dphi));
}
