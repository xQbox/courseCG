/* Тесты трассировки луча и классификации (inc/trace.h). */
#include "test_util.h"
#include "metric.h"
#include "trace.h"

static geo_params_t make_params(void)
{
    geo_params_t p;
    p.disk_r1 = 2.2; p.disk_r2 = 5.2;
    p.escape_r = 40.0; p.h = 0.05;
    p.max_steps = 8000; p.scheme = SCHEME_RK4; p.adaptive = 0;
    p.sources = NULL; p.n_sources = 0;
    return p;
}

void test_trace_run(void)
{
    geo_params_t p = make_params();

    /* луч прямо в центр -> тень */
    {
        vec3_t o = { 18.0, 0.0, 0.0 };
        vec3_t d = norm(scale(o, -1.0));
        double E;
        geo_state_t s = init_ray((ray_t){ o, d }, &E);
        CHECK_TRUE(trace_ray(s, E, p).kind == HIT_SHADOW);
    }

    /* луч прочь от ЧД -> фон */
    {
        vec3_t o = { 18.0, 0.0, 0.0 };
        vec3_t d = { 0.0, 0.0, 1.0 };
        double E;
        geo_state_t s = init_ray((ray_t){ o, d }, &E);
        CHECK_TRUE(trace_ray(s, E, p).kind == HIT_BG);
    }

    /* луч в источник -> HIT_SOURCE с его цветом */
    {
        source_t src = { { 18.0, 0.0, 20.0 }, 4.0, { 1.0, 1.0, 0.0 } };
        p.sources = &src;
        p.n_sources = 1;
        vec3_t o = { 18.0, 0.0, 0.0 };
        vec3_t d = { 0.0, 0.0, 1.0 };
        double E;
        geo_state_t s = init_ray((ray_t){ o, d }, &E);
        hit_t hit = trace_ray(s, E, p);
        CHECK_TRUE(hit.kind == HIT_SOURCE);
        CHECK_VEC(hit.src_color, 1.0, 1.0, 0.0);
    }
}
