/* Модульные тесты операций над vec3_t (inc/linear.h). */
#include "test_util.h"

static void test_dot(void)
{
    CHECK_DBL(dot((vec3_t){1,2,3}, (vec3_t){4,5,6}), 32);   /* 4+10+18 */
    CHECK_DBL(dot((vec3_t){1,0,0}, (vec3_t){0,1,0}), 0);    /* ортогональные */
    CHECK_DBL(dot((vec3_t){2,0,0}, (vec3_t){2,0,0}), 4);    /* = |a|^2 */
}

static void test_cross(void)
{
    CHECK_VEC(cross((vec3_t){1,0,0}, (vec3_t){0,1,0}), 0, 0, 1);
    CHECK_VEC(cross((vec3_t){0,1,0}, (vec3_t){0,0,1}), 1, 0, 0);
    CHECK_VEC(cross((vec3_t){0,0,1}, (vec3_t){1,0,0}), 0, 1, 0);
    CHECK_VEC(cross((vec3_t){2,3,4}, (vec3_t){2,3,4}), 0, 0, 0);   /* параллельные */
    CHECK_VEC(cross((vec3_t){0,1,0}, (vec3_t){1,0,0}), 0, 0, -1);  /* антикоммутативность */
}

static void test_add_sub(void)
{
    CHECK_VEC(add((vec3_t){1,2,3}, (vec3_t){4,5,6}), 5, 7, 9);
    CHECK_VEC(sub((vec3_t){4,5,6}, (vec3_t){1,2,3}), 3, 3, 3);
}

static void test_scale(void)
{
    CHECK_VEC(scale((vec3_t){1,2,3},  2.0),  2,  4,  6);
    CHECK_VEC(scale((vec3_t){1,2,3},  0.0),  0,  0,  0);
    CHECK_VEC(scale((vec3_t){1,2,3}, -1.0), -1, -2, -3);
}

static void test_len(void)
{
    CHECK_DBL(len((vec3_t){3,4,0}), 5);
    CHECK_DBL(len((vec3_t){0,0,0}), 0);
    CHECK_DBL(len((vec3_t){1,1,1}), sqrt(3.0));
}

static void test_norm(void)
{
    CHECK_VEC(norm((vec3_t){3,4,0}), 0.6, 0.8, 0.0);
    CHECK_DBL(len(norm((vec3_t){7,-3,2})), 1);                       /* единичная длина */
    CHECK_VEC(norm((vec3_t){0,0,0}), 0, 0, 0);                       /* guard: без NaN */
    CHECK_VEC(scale(norm((vec3_t){3,4,0}), len((vec3_t){3,4,0})), 3, 4, 0);  /* v=len·norm */
}

void test_linear_run(void)
{
    test_dot();
    test_cross();
    test_add_sub();
    test_scale();
    test_len();
    test_norm();
}
