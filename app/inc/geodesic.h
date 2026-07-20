#ifndef GEODESIC_H_
#define GEODESIC_H_

/*
 * Состояние фотонной геодезики в метрике Шварцшильда:
 * сферические координаты (r, theta, phi) и их производные по
 * аффинному параметру lambda. E (сохраняющаяся энергия) передаётся отдельно.
 */
typedef struct {
    double r, theta, phi;
    double dr, dtheta, dphi;
} geo_state_t;

/* Схемы численного интегрирования системы 6 ОДУ. */
typedef enum {
    SCHEME_RK2 = 0,     /* Рунге-Кутта 2-го порядка (метод средней точки) */
    SCHEME_RK4,         /* Рунге-Кутта 4-го порядка (классический)        */
    SCHEME_ROSENBROCK   /* полунеявная схема Розенброка (Розенброк-Эйлер)  */
} integ_scheme_t;

/* Правые части системы: возвращает d(state)/d(lambda). */
geo_state_t geodesic_rhs(geo_state_t s, double E);

/* Один шаг конкретной схемы. */
geo_state_t rk2_step(geo_state_t s, double E, double h);
geo_state_t rk4_step(geo_state_t s, double E, double h);
geo_state_t rosenbrock_step(geo_state_t s, double E, double h);

/* Диспетчер: один шаг выбранной схемы. */
geo_state_t integ_step(geo_state_t s, double E, double h, integ_scheme_t scheme);

#endif /* GEODESIC_H_ */
