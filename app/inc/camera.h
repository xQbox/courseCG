#ifndef CAMERA_H_
#define CAMERA_H_
#include "linear.h"

// 3 степени сводобы камеры
// камера двигается только по сфере
// азимут - долгота, широта, радиус 
typedef struct { double az, el, R, fov; } camera_t;
// стартовая позиция и направление луча
typedef struct { vec3_t origin, dir; } ray_t;
typedef struct {
    vec3_t pos;                // позиция камеры
    vec3_t forward, right, up; // ортонормированный базис
    double scale;              // высота окна
    double aspect;             /* 
                                ширина окна в безрамерном варианте,  
                                ширина / 2 = scale * aspect
                                */
} camera_basis_t;

/* предрасчёт камеры из параметров (один раз на кадр) */
camera_basis_t camera_setup(camera_t cam, int w, int h);
/* пиксель -> первичный луч  */
ray_t camera_ray(camera_basis_t b, int x, int y, int w, int h);
/* интерактивное управление: поворот по сфере и зум */
void camera_orbit(camera_t *cam, double d_az, double d_el);
void camera_zoom(camera_t *cam, double factor);

#endif // CAMERA_H_
