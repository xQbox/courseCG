#ifndef IMAGE_H_
#define IMAGE_H_

#include <stdint.h>
#include "linear.h"

/* Цвет rgb in [0,1] -> упакованный ARGB8888. */
uint32_t pack_color(vec3_t c);

/* Запись буфера ARGB в файл PPM (P6). Возвращает 0 при успехе. */
int write_ppm(const char *path, const uint32_t *px, int w, int h);

#endif /* IMAGE_H_ */
