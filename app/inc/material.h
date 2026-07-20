#ifndef MATERIAL_H_
#define MATERIAL_H_

#include "linear.h"

/* Материал поверхности (модель Уиттеда: локальный Фонг + отражение/преломление). */
typedef struct {
    vec3_t color;        /* собственный цвет */
    double ambient;      /* k_a */
    double diffuse;      /* k_d */
    double specular;     /* k_s */
    double shininess;    /* показатель блеска n */
    double reflect;      /* доля отражения  [0,1] */
    double transparency; /* доля прозрачности [0,1] */
    double ior;          /* показатель преломления */
} material_t;

/* Объект сцены — сфера с материалом. */
typedef struct {
    vec3_t center;
    double radius;
    material_t mat;
} object_t;

#endif /* MATERIAL_H_ */
