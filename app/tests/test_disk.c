/* Тесты эмиссионной окраски диска (inc/disk.h). */
#include "test_util.h"
#include "disk.h"

void test_disk_run(void)
{
    vec3_t inner = disk_color(2.2, 2.2, 5.2);   /* внутренний край */
    vec3_t outer = disk_color(5.2, 2.2, 5.2);   /* внешний край */

    /* внутренний край ярче внешнего */
    CHECK_TRUE(len(inner) > len(outer));

    /* все компоненты в [0,1] */
    CHECK_TRUE(inner.x >= 0.0 && inner.x <= 1.0);
    CHECK_TRUE(inner.y >= 0.0 && inner.y <= 1.0);
    CHECK_TRUE(inner.z >= 0.0 && inner.z <= 1.0);
    CHECK_TRUE(outer.x >= 0.0 && outer.x <= 1.0);
    CHECK_TRUE(outer.y >= 0.0 && outer.y <= 1.0);
    CHECK_TRUE(outer.z >= 0.0 && outer.z <= 1.0);

    /* красная компонента доминирует (оранжево-красный диск) */
    CHECK_TRUE(inner.x >= inner.z);
    CHECK_TRUE(outer.x >= outer.z);
}
