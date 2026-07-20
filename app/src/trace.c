#include "trace.h"

#include <math.h>

#include "metric.h"

static vec3_t sph_to_cart(geo_state_t s)
{
    double st = sin(s.theta);
    return (vec3_t){s.r * st * cos(s.phi), s.r * st * sin(s.phi),
                    s.r * cos(s.theta)};
}

static vec3_t velocity_to_cartesian(geo_state_t s)
{
    double st = sin(s.theta), ct = cos(s.theta);
    double sp = sin(s.phi), cp = cos(s.phi);
    double vx =
        s.dr * st * cp + s.r * ct * cp * s.dtheta - s.r * st * sp * s.dphi;
    double vy =
        s.dr * st * sp + s.r * ct * sp * s.dtheta + s.r * st * cp * s.dphi;
    double vz = s.dr * ct - s.r * st * s.dtheta;
    return norm((vec3_t){vx, vy, vz});
}

static double e_error(geo_state_t s, double E)
{
    if (!isfinite(s.r) || s.r <= 0.0)
        return 0.0;
    double f = 1.0 - RS / s.r;
    if (f <= 0.0)
        return 0.0;
    double st = sin(s.theta);
    double val = s.dr * s.dr / f +
                 s.r * s.r * (s.dtheta * s.dtheta + st * st * s.dphi * s.dphi);
    if (val < 0.0)
        val = 0.0;
    double e_now = f * sqrt(val);
    return (E != 0.0) ? fabs(e_now - E) / fabs(E) : 0.0;
}

static int seg_sphere(vec3_t prev, vec3_t cur, vec3_t center, double radius,
                      double *t_out)
{
    vec3_t d = sub(cur, prev);
    vec3_t o = sub(prev, center);
    double a = dot(d, d);
    double b = 2.0 * dot(o, d);
    double c = dot(o, o) - radius * radius;
    if (a < 1e-30)
        return 0;
    double disc = b * b - 4.0 * a * c;
    if (disc < 0.0)
        return 0;
    double sq = sqrt(disc);
    double t1 = (-b - sq) / (2.0 * a);
    double t2 = (-b + sq) / (2.0 * a);
    double t = -1.0;
    if (t1 >= 0.0 && t1 <= 1.0)
        t = t1;
    else if (t2 >= 0.0 && t2 <= 1.0)
        t = t2;
    if (t < 0.0)
        return 0;
    *t_out = t;
    return 1;
}

hit_t trace_ray(geo_state_t s, double E, geo_params_t p)
{
    hit_t res;
    res.kind = HIT_BG;
    res.disk_radius = 0.0;
    res.src_color = (vec3_t){0, 0, 0};
    res.dir = (vec3_t){0, 0, 0};
    res.hit_pos = (vec3_t){0, 0, 0};
    res.hit_dir = (vec3_t){0, 0, 0};
    res.normal = (vec3_t){0, 0, 0};
    res.obj = -1;
    res.steps = 0;
    res.e_err = 0.0;

    vec3_t prev = sph_to_cart(s);
    int i;
    for (i = 0; i < p.max_steps; i++)
    {
        double h_step = p.h;
        if (p.adaptive && s.r > 5.0)
        {
            h_step = p.h * (s.r / 5.0);
            if (h_step > p.h * 16.0)
                h_step = p.h * 16.0;
        }
        s = integ_step(s, E, h_step, p.scheme);

        if (!isfinite(s.r) || s.r <= RS * 1.001)
        {
            res.kind = HIT_SHADOW;
            break;
        }

        vec3_t cur = sph_to_cart(s);

        double best_t = 2.0;
        hit_kind_t best_kind = HIT_BG;
        int best_obj = -1;
        vec3_t best_srccol = {0, 0, 0};
        double best_diskr = 0.0;

        if (prev.y * cur.y < 0.0)
        {
            double denom = prev.y - cur.y;
            double td = (denom != 0.0) ? prev.y / denom : 0.0;
            vec3_t xi = add(prev, scale(sub(cur, prev), td));
            double rho = hypot(xi.x, xi.z);
            if (rho >= p.disk_r1 && rho <= p.disk_r2 && td < best_t)
            {
                best_t = td;
                best_kind = HIT_DISK;
                best_diskr = rho;
            }
        }
        for (int k = 0; k < p.n_sources; k++)
        {
            double t;
            if (seg_sphere(prev, cur, p.sources[k].center, p.sources[k].radius,
                           &t) &&
                t < best_t)
            {
                best_t = t;
                best_kind = HIT_SOURCE;
                best_srccol = p.sources[k].color;
            }
        }
        for (int k = 0; k < p.n_objects; k++)
        {
            double t;
            if (seg_sphere(prev, cur, p.objects[k].center, p.objects[k].radius,
                           &t) &&
                t < best_t)
            {
                best_t = t;
                best_kind = HIT_OBJECT;
                best_obj = k;
            }
        }

        if (best_kind != HIT_BG)
        {
            vec3_t hp = add(prev, scale(sub(cur, prev), best_t));
            res.kind = best_kind;
            if (best_kind == HIT_DISK)
            {
                res.disk_radius = best_diskr;
            }
            else if (best_kind == HIT_SOURCE)
            {
                res.src_color = best_srccol;
            }
            else
            {
                res.obj = best_obj;
                res.hit_pos = hp;
                res.normal = norm(sub(hp, p.objects[best_obj].center));
                res.hit_dir = norm(sub(cur, prev));
            }
            break;
        }

        if (s.r > p.escape_r && s.dr > 0.0)
        {
            res.kind = HIT_BG;
            res.dir = velocity_to_cartesian(s);
            break;
        }
        prev = cur;
    }

    res.steps = i;
    if (res.kind == HIT_BG && i >= p.max_steps)
        res.dir = velocity_to_cartesian(s);
    res.e_err = e_error(s, E);
    return res;
}
