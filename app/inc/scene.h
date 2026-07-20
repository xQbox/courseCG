#ifndef SCENE_H_
#define SCENE_H_

#include <stdint.h>
#include "camera.h"
#include "trace.h"     /* source_t, object_t, geo_params_t */

#define SCENE_MAX_SOURCES 4
#define SCENE_MAX_OBJECTS 4

/* Полное описание сцены: камера, диск, схема, источники и объекты. */
typedef struct {
    camera_t cam;
    double disk_r1, disk_r2;
    double escape_r, h;
    int    max_steps;
    integ_scheme_t scheme;
    int    adaptive;
    source_t sources[SCENE_MAX_SOURCES];
    int    n_sources;
    object_t objects[SCENE_MAX_OBJECTS];
    int    n_objects;
} scene_t;

scene_t scene_default(void);
void scene_render(const scene_t *sc, uint32_t *px, int w, int h);
void scene_render_ex(const scene_t *sc, uint32_t *px, int w, int h, double *out_mean_eerr);

#endif /* SCENE_H_ */
