#ifndef METRIC_H_
#define METRIC_H_

#include "linear.h"
#include "camera.h"    /* ray_t */
#include "geodesic.h"  /* geo_state_t */

/*
 * Метрика Шварцшильда в безразмерных геометрических единицах (G = c = 1):
 * гравитационный радиус r_s = 1 (горизонт событий r = 1, фотонная сфера r = 1.5).
 */
#define RS 1.0

/* Метрическая функция f(r) = 1 - r_s/r. */
double f_metric(double r);

/* Декартовы координаты -> сферические (полярная ось Z: theta от +Z). */
void to_spherical(vec3_t p, double *r, double *theta, double *phi);

/* Сферические -> декартовы (полярная ось Z). */
vec3_t to_cartesian(double r, double theta, double phi);

/*
 * Инициализация состояния геодезики из камерного луча.
 * Возвращает (r, theta, phi, dr, dtheta, dphi); *E_out - сохраняющаяся энергия,
 * нормирующая луч на нуль-геодезику (ds^2 = 0).
 */
geo_state_t init_ray(ray_t ray, double *E_out);

#endif /* METRIC_H_ */
