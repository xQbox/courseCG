#ifndef SHADE_H_
#define SHADE_H_

#include "linear.h"
#include "camera.h"   /* ray_t */
#include "trace.h"    /* geo_params_t */

/*
 * Рекурсивная окраска луча по глобальной модели освещения Уиттеда:
 * локальный Фонг (с теневыми лучами) + зеркальное отражение + преломление.
 * Все вторичные лучи — геодезики (искривляются гравитацией).
 */
vec3_t trace_and_shade(ray_t ray, geo_params_t p, int depth);

#endif /* SHADE_H_ */
