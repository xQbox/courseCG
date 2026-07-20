/* Тесты орбитальной камеры (inc/camera.h). */
#include "test_util.h"
#include "camera.h"

void test_camera_run(void)
{
    camera_t cam = { 0.0, 1.0, 18.0, 60.0 };
    int W = 400, H = 300;
    camera_basis_t b = camera_setup(cam, W, H);

    /* базис ортонормирован */
    CHECK_NEAR(len(b.forward), 1.0, 1e-9);
    CHECK_NEAR(len(b.right),   1.0, 1e-9);
    CHECK_NEAR(len(b.up),      1.0, 1e-9);
    CHECK_NEAR(dot(b.forward, b.right), 0.0, 1e-9);
    CHECK_NEAR(dot(b.forward, b.up),    0.0, 1e-9);
    CHECK_NEAR(dot(b.right,   b.up),    0.0, 1e-9);

    /* центральный пиксель смотрит почти "вперёд", |dir| = 1 */
    ray_t c = camera_ray(b, W / 2, H / 2, W, H);
    CHECK_NEAR(len(c.dir), 1.0, 1e-9);
    CHECK_TRUE(dot(c.dir, b.forward) > 0.99);
    CHECK_VEC(c.origin, b.pos.x, b.pos.y, b.pos.z);   /* origin = позиция камеры */

    /* клампы зума */
    camera_t z = { 0.0, 1.0, 18.0, 60.0 };
    camera_zoom(&z, 0.001);
    CHECK_NEAR(z.R, 3.0, 1e-9);                       /* нижний кламп */
    camera_zoom(&z, 1000.0);
    CHECK_NEAR(z.R, 80.0, 1e-9);                      /* верхний кламп */
}
