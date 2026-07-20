#include "shade.h"

#include <math.h>

#include "disk.h"   /* disk_color */
#include "metric.h" /* init_ray */

#define MAX_DEPTH 4

static vec3_t vmul(vec3_t a, vec3_t b)
{
    return (vec3_t){a.x * b.x, a.y * b.y, a.z * b.z};
}

static vec3_t reflect_dir(vec3_t I, vec3_t N)
{
    return sub(I, scale(N, 2.0 * dot(I, N)));
}

static int refract_dir(vec3_t I, vec3_t N, double ior, vec3_t *out)
{
    double cosi = dot(I, N);
    double eta;
    vec3_t n = N;
    if (cosi < 0.0)
    {
        cosi = -cosi;
        eta = 1.0 / ior;
    }
    else
    {
        n = scale(N, -1.0);
        eta = ior;
    }
    double k = 1.0 - eta * eta * (1.0 - cosi * cosi);
    if (k < 0.0)
        return 0;
    *out = norm(add(scale(I, eta), scale(n, eta * cosi - sqrt(k))));
    return 1;
}

static int in_shadow(vec3_t P, int li, geo_params_t p)
{
    vec3_t L = norm(sub(p.sources[li].center, P));
    double E;
    geo_state_t s = init_ray((ray_t){add(P, scale(L, 1e-3)), L}, &E);
    geo_params_t sp = p;
    sp.adaptive = 0;
    sp.max_steps = 3000;
    hit_t h = trace_ray(s, E, sp);
    return (h.kind == HIT_SHADOW || h.kind == HIT_DISK || h.kind == HIT_OBJECT);
}

static vec3_t phong(vec3_t P, vec3_t N, vec3_t V, material_t m, geo_params_t p)
{
    vec3_t col = scale(m.color, m.ambient);
    for (int i = 0; i < p.n_sources; i++)
    {
        if (in_shadow(P, i, p))
            continue;
        vec3_t L = norm(sub(p.sources[i].center, P));
        double diff = dot(N, L);
        if (diff < 0.0)
            diff = 0.0;
        col = add(col,
                  scale(vmul(m.color, p.sources[i].color), m.diffuse * diff));
        vec3_t H = norm(add(L, V));
        double sp = dot(N, H);
        if (sp < 0.0)
            sp = 0.0;
        sp = pow(sp, m.shininess);
        col = add(col, scale(p.sources[i].color, m.specular * sp));
    }
    return col;
}

vec3_t trace_and_shade(ray_t ray, geo_params_t p, int depth)
{
    double E;
    geo_state_t s = init_ray(ray, &E);
    hit_t hit = trace_ray(s, E, p);

    switch (hit.kind)
    {
    case HIT_SHADOW:
        return (vec3_t){0, 0, 0};
    case HIT_DISK:
        return disk_color(hit.disk_radius, p.disk_r1, p.disk_r2);
    case HIT_SOURCE:
        return hit.src_color;
    case HIT_BG:
        return (vec3_t){0, 0, 0};
    case HIT_OBJECT:
    {
        material_t m = p.objects[hit.obj].mat;
        vec3_t N = hit.normal;
        vec3_t I = hit.hit_dir;
        vec3_t V = scale(I, -1.0);
        vec3_t col = phong(hit.hit_pos, N, V, m, p);

        if (depth < MAX_DEPTH)
        {
            if (m.reflect > 0.0)
            {
                vec3_t rd = reflect_dir(I, N);
                ray_t rr = {add(hit.hit_pos, scale(N, 1e-3)), rd};
                col = add(col,
                          scale(trace_and_shade(rr, p, depth + 1), m.reflect));
            }
            if (m.transparency > 0.0)
            {
                vec3_t td;
                if (refract_dir(I, N, m.ior, &td))
                {
                    ray_t tr = {add(hit.hit_pos, scale(td, 1e-3)), td};
                    col = add(col, scale(trace_and_shade(tr, p, depth + 1),
                                         m.transparency));
                }
            }
        }
        return col;
    }
    }
    return (vec3_t){0, 0, 0};
}
