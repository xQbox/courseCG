#ifndef TEST_UTIL_H_
#define TEST_UTIL_H_

/*
 * Минимальный набор макросов для модульных тестов (без внешних зависимостей).
 * Сравнение double — только с допуском. Счётчики общие (определены в test_main.c).
 */
#include <stdio.h>
#include <math.h>
#include "linear.h"

#define EPS 1e-9

extern int g_run;
extern int g_fail;

#define CHECK_DBL(expr, want) do {                                      \
    g_run++;                                                            \
    double dgot = (expr);                                               \
    if (fabs(dgot - (double)(want)) > EPS) {                            \
        g_fail++;                                                       \
        printf("FAIL %s:%d  %s = %g, want %g\n",                        \
               __FILE__, __LINE__, #expr, dgot, (double)(want));        \
    }                                                                   \
} while (0)

#define CHECK_NEAR(expr, want, tol) do {                                \
    g_run++;                                                            \
    double dgot = (expr);                                               \
    if (fabs(dgot - (double)(want)) > (double)(tol)) {                  \
        g_fail++;                                                       \
        printf("FAIL %s:%d  %s = %g, want %g (tol %g)\n",               \
               __FILE__, __LINE__, #expr, dgot, (double)(want), (double)(tol)); \
    }                                                                   \
} while (0)

#define CHECK_TRUE(expr) do {                                           \
    g_run++;                                                            \
    if (!(expr)) {                                                      \
        g_fail++;                                                       \
        printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #expr);          \
    }                                                                   \
} while (0)

#define CHECK_VEC(expr, wx, wy, wz) do {                                \
    g_run++;                                                            \
    vec3_t vgot = (expr);                                               \
    if (fabs(vgot.x-(wx)) > EPS ||                                      \
        fabs(vgot.y-(wy)) > EPS ||                                      \
        fabs(vgot.z-(wz)) > EPS) {                                      \
        g_fail++;                                                       \
        printf("FAIL %s:%d  %s = (%g,%g,%g), want (%g,%g,%g)\n",        \
               __FILE__, __LINE__, #expr,                               \
               vgot.x, vgot.y, vgot.z,                                  \
               (double)(wx), (double)(wy), (double)(wz));               \
    }                                                                   \
} while (0)

#endif /* TEST_UTIL_H_ */
