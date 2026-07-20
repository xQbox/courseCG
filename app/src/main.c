#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "camera.h"
#include "image.h"
#include "scene.h"

static integ_scheme_t parse_scheme(const char *s)
{
    if (!s)
        return SCHEME_RK4;
    if (strcmp(s, "rk2") == 0)
        return SCHEME_RK2;
    if (strcmp(s, "rosenbrock") == 0 || strcmp(s, "ros") == 0)
        return SCHEME_ROSENBROCK;
    return SCHEME_RK4;
}

static const char *scheme_name(integ_scheme_t s)
{
    switch (s)
    {
    case SCHEME_RK2:
        return "rk2";
    case SCHEME_ROSENBROCK:
        return "rosenbrock";
    default:
        return "rk4";
    }
}

static double now_sec(void) { return omp_get_wtime(); }

static int mode_render(int argc, char **argv)
{
    int w = (argc > 2) ? atoi(argv[2]) : 400;
    int h = (argc > 3) ? atoi(argv[3]) : 300;
    const char *out = (argc > 4) ? argv[4] : "render.ppm";
    integ_scheme_t scheme = parse_scheme((argc > 5) ? argv[5] : NULL);

    scene_t sc = scene_default();
    sc.scheme = scheme;
    if (argc > 6)
        sc.h = atof(argv[6]);

    uint32_t *px = malloc((size_t)w * h * sizeof(uint32_t));
    double t0 = now_sec();
    scene_render(&sc, px, w, h);
    double dt = now_sec() - t0;
    write_ppm(out, px, w, h);
    printf("render %dx%d scheme=%s: %.2f s -> %s\n", w, h, scheme_name(scheme),
           dt, out);

    free(px);
    return 0;
}

static int mode_bench(void)
{
    static const int res[][2] = {{80, 60},   {120, 90},  {160, 120},
                                 {200, 150}, {240, 180}, {300, 225}};
    int n = (int)(sizeof(res) / sizeof(res[0]));

    scene_t sc = scene_default();

    printf("# threads=%d\n# width height pixels time_s (scheme=rk4)\n",
           omp_get_max_threads());
    for (int i = 0; i < n; i++)
    {
        int w = res[i][0], h = res[i][1];
        uint32_t *px = malloc((size_t)w * h * sizeof(uint32_t));
        double t0 = now_sec();
        scene_render(&sc, px, w, h);
        double dt = now_sec() - t0;
        printf("%d %d %d %.4f\n", w, h, w * h, dt);
        free(px);
    }
    return 0;
}

static int mode_compare(void)
{
    const int W = 200, H = 150;
    const integ_scheme_t schemes[3] = {SCHEME_RK2, SCHEME_RK4,
                                       SCHEME_ROSENBROCK};
    const double hs[3] = {0.05, 0.2, 0.5};

    scene_t sc = scene_default();
    sc.adaptive = 0;
    uint32_t *px = malloc((size_t)W * H * sizeof(uint32_t));

    printf("# scheme h time_s mean_Eerr\n");
    for (int k = 0; k < 3; k++)
    {
        for (int j = 0; j < 3; j++)
        {
            sc.scheme = schemes[k];
            sc.h = hs[j];
            double eerr = 0.0;
            double t0 = now_sec();
            scene_render_ex(&sc, px, W, H, &eerr);
            double dt = now_sec() - t0;
            char fn[80];
            snprintf(fn, sizeof(fn), "compare_%s_h%03d.ppm",
                     scheme_name(schemes[k]), (int)(hs[j] * 100 + 0.5));
            write_ppm(fn, px, W, H);
            printf("%s %.2f %.3f %.3e\n", scheme_name(schemes[k]), hs[j], dt,
                   eerr);
        }
    }
    free(px);
    return 0;
}

static int mode_window(void)
{
    SDL_SetMainReady();
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    const int FW = 1000, FH = 800, LW = 100, LH = 100;
    SDL_Window *win =
        SDL_CreateWindow("Chernaya dyra - kursovaya KG", SDL_WINDOWPOS_CENTERED,
                         SDL_WINDOWPOS_CENTERED, FW, FH, 0);
    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    SDL_Texture *tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                         SDL_TEXTUREACCESS_STREAMING, FW, FH);

    scene_t sc = scene_default();
    uint32_t *full = malloc((size_t)FW * FH * sizeof(uint32_t));
    uint32_t *low = malloc((size_t)LW * LH * sizeof(uint32_t));

    int running = 1, dirty = 1, dragging = 0, lastx = 0, lasty = 0;
    while (running)
    {
        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
            {
                running = 0;
            }
            else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)
            {
                running = 0;
            }
            else if (e.type == SDL_MOUSEBUTTONDOWN &&
                     e.button.button == SDL_BUTTON_LEFT)
            {
                dragging = 1;
                lastx = e.button.x;
                lasty = e.button.y;
            }
            else if (e.type == SDL_MOUSEBUTTONUP &&
                     e.button.button == SDL_BUTTON_LEFT)
            {
                dragging = 0;
                dirty = 1;
            }
            else if (e.type == SDL_MOUSEMOTION && dragging)
            {
                int dx = e.motion.x - lastx, dy = e.motion.y - lasty;
                lastx = e.motion.x;
                lasty = e.motion.y;
                camera_orbit(&sc.cam, -dx * 0.01, dy * 0.01);
                dirty = 1;
            }
            else if (e.type == SDL_MOUSEWHEEL)
            {
                camera_zoom(&sc.cam, e.wheel.y > 0 ? 0.9 : 1.1);
                dirty = 1;
            }
        }
        if (dirty)
        {
            if (dragging)
            {
                scene_render(&sc, low, LW, LH);
                for (int y = 0; y < FH; y++)
                    for (int x = 0; x < FW; x++)
                    {
                        int sx = x * LW / FW, sy = y * LH / FH;
                        full[y * FW + x] = low[sy * LW + sx];
                    }
            }
            else
            {
                scene_render(&sc, full, FW, FH);
            }
            SDL_UpdateTexture(tex, NULL, full, FW * (int)sizeof(uint32_t));
            SDL_RenderClear(ren);
            SDL_RenderCopy(ren, tex, NULL, NULL);
            SDL_RenderPresent(ren);
            dirty = 0;
        }
        SDL_Delay(2);
    }

    free(full);
    free(low);
    SDL_DestroyTexture(tex);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}

int main(int argc, char **argv)
{
    if (argc > 1 && strcmp(argv[1], "render") == 0)
        return mode_render(argc, argv);
    if (argc > 1 && strcmp(argv[1], "bench") == 0)
        return mode_bench();
    if (argc > 1 && strcmp(argv[1], "compare") == 0)
        return mode_compare();
    return mode_window();
}
