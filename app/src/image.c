#include "image.h"

#include <stdio.h>

static int to_byte(double v)
{
    v = v * 255.0 + 0.5;
    if (v < 0.0)
        v = 0.0;
    if (v > 255.0)
        v = 255.0;
    return (int)v;
}

uint32_t pack_color(vec3_t c)
{
    uint32_t r = (uint32_t)to_byte(c.x);
    uint32_t g = (uint32_t)to_byte(c.y);
    uint32_t b = (uint32_t)to_byte(c.z);
    return 0xFF000000u | (r << 16) | (g << 8) | b;
}

int write_ppm(const char *path, const uint32_t *px, int w, int h)
{
    FILE *f = fopen(path, "wb");
    if (!f)
        return -1;
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    for (int i = 0; i < w * h; i++)
    {
        uint32_t p = px[i];
        unsigned char rgb[3] = {(unsigned char)((p >> 16) & 0xFF),
                                (unsigned char)((p >> 8) & 0xFF),
                                (unsigned char)(p & 0xFF)};
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
    return 0;
}
