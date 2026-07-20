#include "camera.h"

#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static double clampd(double v, double lo, double hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

camera_basis_t camera_setup(camera_t cam, int w, int h)
{
    double el = clampd(cam.el, 0.01, M_PI - 0.01);
    vec3_t pos = {cam.R * sin(el) * cos(cam.az), cam.R * cos(el),
                  cam.R * sin(el) * sin(cam.az)};
    vec3_t target = {0.0, 0.0, 0.0};

    vec3_t forward = norm(sub(target, pos));
    vec3_t right = norm(cross(forward, (vec3_t){0.0, 1.0, 0.0}));
    vec3_t up = cross(right, forward);

    camera_basis_t b;
    b.pos = pos;
    b.forward = forward;
    b.right = right;
    b.up = up;
    b.scale = tan(cam.fov * M_PI / 180.0 * 0.5);
    b.aspect = (double)w / (double)h;
    return b;
}

ray_t camera_ray(camera_basis_t b, int x, int y, int w, int h)
{
    double u = (2.0 * ((double)x + 0.5) / (double)w - 1.0) * b.aspect * b.scale;
    double v = (1.0 - 2.0 * ((double)y + 0.5) / (double)h) * b.scale;
    vec3_t dir = norm(add(add(scale(b.right, u), scale(b.up, -v)), b.forward));
    return (ray_t){b.pos, dir};
}

void camera_orbit(camera_t *cam, double d_az, double d_el)
{
    cam->az += d_az;
    cam->el = clampd(cam->el - d_el, 0.05, M_PI - 0.05);
}

void camera_zoom(camera_t *cam, double factor)
{
    cam->R = clampd(cam->R * factor, 3.0, 80.0);
}
