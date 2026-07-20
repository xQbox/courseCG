#include "metric.h"

#include <math.h>

double f_metric(double r) { return 1.0 - RS / r; }

void to_spherical(vec3_t p, double *r, double *theta, double *phi)
{
    double rr = len(p);
    double c = p.z / rr;
    if (c < -1.0)
        c = -1.0;
    if (c > 1.0)
        c = 1.0;
    *r = rr;
    *theta = acos(c);
    *phi = atan2(p.y, p.x);
}

vec3_t to_cartesian(double r, double theta, double phi)
{
    double st = sin(theta);
    return (vec3_t){r * st * cos(phi), r * st * sin(phi), r * cos(theta)};
}

geo_state_t init_ray(ray_t ray, double *E_out)
{
    double r, theta, phi;
    to_spherical(ray.origin, &r, &theta, &phi);

    double st = sin(theta), ct = cos(theta);
    double sp = sin(phi), cp = cos(phi);
    double dx = ray.dir.x, dy = ray.dir.y, dz = ray.dir.z;

    double dr = st * cp * dx + st * sp * dy + ct * dz;
    double dtheta = (ct * cp * dx + ct * sp * dy - st * dz) / r;
    double dphi = (-sp * dx + cp * dy) / (r * st);

    double f = f_metric(r);
    double dt_dL =
        sqrt(dr * dr / f + r * r * (dtheta * dtheta + st * st * dphi * dphi));
    *E_out = f * dt_dL;

    return (geo_state_t){r, theta, phi, dr, dtheta, dphi};
}
