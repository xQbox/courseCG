#include <stdio.h>
#include "test_util.h"

int g_run = 0;
int g_fail = 0;

void test_linear_run(void);
void test_metric_run(void);
void test_camera_run(void);
void test_geodesic_run(void);
void test_trace_run(void);
void test_disk_run(void);

int main(void)
{
    test_linear_run();
    test_metric_run();
    test_camera_run();
    test_geodesic_run();
    test_trace_run();
    test_disk_run();

    printf("\n%d checks: %d passed, %d failed\n",
           g_run, g_run - g_fail, g_fail);
    return g_fail ? 1 : 0;
}
