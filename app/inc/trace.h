#ifndef TRACE_H_
#define TRACE_H_

#include "linear.h"
#include "geodesic.h"
#include "material.h"

/* Светящийся источник-сфера (он же точечный свет для Фонга). */
typedef struct {
    vec3_t center;
    double radius;
    vec3_t color;
} source_t;

/* Чем закончился луч. */
typedef enum {
    HIT_SHADOW = 0,   /* под горизонт -> тень          */
    HIT_DISK,         /* аккреционный диск             */
    HIT_SOURCE,       /* источник света                */
    HIT_OBJECT,       /* затеняемый объект (сфера)      */
    HIT_BG            /* ушёл на бесконечность -> фон   */
} hit_kind_t;

/* Параметры трассировки: физика + объекты сцены. */
typedef struct {
    double disk_r1, disk_r2;
    double escape_r, h;
    int    max_steps;
    integ_scheme_t scheme;
    int    adaptive;
    const source_t *sources;  int n_sources;
    const object_t *objects;  int n_objects;
} geo_params_t;

/* Результат трассировки одного луча. */
typedef struct {
    hit_kind_t kind;
    double disk_radius;   /* HIT_DISK */
    vec3_t src_color;     /* HIT_SOURCE */
    vec3_t dir;           /* HIT_BG: итоговое направление */
    vec3_t hit_pos;       /* HIT_OBJECT: точка на поверхности */
    vec3_t hit_dir;       /* HIT_OBJECT: входящее направление (декарт) */
    vec3_t normal;        /* HIT_OBJECT: внешняя нормаль */
    int    obj;           /* HIT_OBJECT: индекс объекта */
    int    steps;
    double e_err;
} hit_t;

/* Проследить один луч до ближайшей развязки (удаление невидимых поверхностей). */
hit_t trace_ray(geo_state_t s, double E, geo_params_t p);

#endif /* TRACE_H_ */
