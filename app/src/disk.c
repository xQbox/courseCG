#include "disk.h"

static double clampd(double v, double lo, double hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

vec3_t disk_color(double radius, double r1, double r2)
{
    double t = clampd((radius - r1) / (r2 - r1), 0.0, 1.0);
    double R = 1.0;
    double G = 0.9 * (1.0 - t) + 0.35 * t;
    double B = 0.5 * (1.0 - t) + 0.05 * t;
    double bright = 1.35 * (1.0 - t) + 0.55 * t;

    vec3_t c = {R * bright, G * bright, B * bright};
    c.x = clampd(c.x, 0.0, 1.0);
    c.y = clampd(c.y, 0.0, 1.0);
    c.z = clampd(c.z, 0.0, 1.0);
    return c;
}
