#ifndef LINEAR_H_
#define LINEAR_H_

#include <math.h>

typedef struct { double x, y, z; } vec3_t;


static inline double dot(vec3_t a, vec3_t b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline vec3_t cross(vec3_t a, vec3_t b)
{
    return (vec3_t){
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

static inline vec3_t add(vec3_t a, vec3_t b)
{
    return (vec3_t){ a.x + b.x, a.y + b.y, a.z + b.z };
}

static inline vec3_t sub(vec3_t a, vec3_t b)
{
    return (vec3_t){ a.x - b.x, a.y - b.y, a.z - b.z };
}

/*
    масштаб вектора:
    s > 1 растягивает, 0 < s < 1 сжимает,
    s = 0 вырождается в точку, s < 0 разворачивает.
*/
static inline vec3_t scale(vec3_t a, double s)
{
    return (vec3_t){ a.x * s, a.y * s, a.z * s };
}

/*
    длина вектора (евклидова норма) - всегда неотрицательная,
    расстояние от 0 до точки (x, y, z).
*/
static inline double len(vec3_t a)
{
    return sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

/*
    нормализация: единичный вектор того же направления.
    для нулевого вектора возвращаем нулевой вектор.
*/
static inline vec3_t norm(vec3_t a)
{
    double l = len(a);
    if (l < 1e-12)
        return (vec3_t){ 0.0, 0.0, 0.0 };
    return scale(a, 1.0 / l);
}

#endif // LINEAR_H_
