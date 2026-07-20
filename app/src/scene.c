#include "scene.h"

#include <stddef.h>

#include "image.h"
#include "metric.h"
#include "shade.h"
#include "trace.h"

scene_t scene_default(void)
{
    scene_t sc;
    sc.cam = (camera_t){0.0, 1.40, 18.0, 60.0}; /* az, el, R, fov */
    sc.disk_r1 = 2.2;
    sc.disk_r2 = 5.2;
    sc.escape_r = 30.0;
    sc.h = 0.05;
    sc.max_steps = 1000;
    sc.scheme = SCHEME_RK4;
    sc.adaptive = 1;

    sc.n_sources = 3;
    sc.sources[0] = (source_t){{-26.0, 0.0, 9.0}, 5.0, {1.0, 0.85, 0.15}};
    sc.sources[1] = (source_t){{-26.0, 0.0, -9.0}, 5.0, {1.0, 0.12, 0.10}};
    sc.sources[2] = (source_t){{14.0, 14.0, 5.0}, 2.0, {1.0, 1.0, 1.0}};

    /* затеняемые объекты (модель Уиттеда: Фонг + отражение/преломление) */
    // sc.n_objects = 3;
    /* зеркальная сфера */
    // sc.objects[0] = (object_t){ { 6.0, 5.0, 8.0 }, 2.5,
    //    { {0.9,0.9,0.9}, 0.05, 0.10, 0.5, 64.0, 0.85, 0.0, 1.0 } };
    /* матовая (Фонг) синяя */
    // sc.objects[1] = (object_t){ { 5.0, -4.0, -7.0 }, 2.5,
    //   { {0.2,0.4,0.9}, 0.15, 0.80, 0.3, 16.0, 0.0, 0.0, 1.0 } };
    /* стеклянная (преломление) */
    // sc.objects[2] = (object_t){ { 9.0, 2.0, 0.0 }, 2.0,
    //  { {0.9,0.9,1.0}, 0.05, 0.10, 0.6, 64.0, 0.10, 0.85, 1.5 } };
    return sc;
}

void scene_render_ex(const scene_t *sc, uint32_t *px, int w, int h,
                     double *out_mean_eerr)
{
    camera_basis_t basis = camera_setup(sc->cam, w, h);

    geo_params_t gp;
    gp.disk_r1 = sc->disk_r1;
    gp.disk_r2 = sc->disk_r2;
    gp.escape_r = sc->escape_r;
    gp.h = sc->h;
    gp.max_steps = sc->max_steps;
    gp.scheme = sc->scheme;
    gp.adaptive = sc->adaptive;
    gp.sources = sc->sources;
    gp.n_sources = sc->n_sources;
    gp.objects = sc->objects;
    gp.n_objects = sc->n_objects;

    double esum = 0.0;
    long ecount = 0;

#pragma omp parallel for schedule(dynamic, 4) reduction(+ : esum, ecount)
    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            ray_t ray = camera_ray(basis, x, y, w, h);
            vec3_t col = trace_and_shade(ray, gp, 0);
            px[y * w + x] = pack_color(col);

            if (out_mean_eerr)
            {
                double E;
                geo_state_t s = init_ray(ray, &E);
                hit_t hit = trace_ray(s, E, gp);
                if (hit.kind == HIT_BG)
                {
                    double ee = hit.e_err;
                    if (!(ee < 1.0))
                        ee = 1.0;
                    esum += ee;
                    ecount++;
                }
            }
        }
    }

    if (out_mean_eerr)
        *out_mean_eerr = ecount ? esum / (double)ecount : 0.0;
}

void scene_render(const scene_t *sc, uint32_t *px, int w, int h)
{
    scene_render_ex(sc, px, w, h, NULL);
}
