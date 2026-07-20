#include "geodesic.h"

#include <math.h>

#include "metric.h" /* RS */

static inline geo_state_t gs_add(geo_state_t a, geo_state_t b)
{
    return (geo_state_t){a.r + b.r,   a.theta + b.theta,   a.phi + b.phi,
                         a.dr + b.dr, a.dtheta + b.dtheta, a.dphi + b.dphi};
}

static inline geo_state_t gs_scale(geo_state_t a, double s)
{
    return (geo_state_t){a.r * s,  a.theta * s,  a.phi * s,
                         a.dr * s, a.dtheta * s, a.dphi * s};
}

static inline geo_state_t gs_axpy(geo_state_t y, double h, geo_state_t k)
{
    return (geo_state_t){y.r + h * k.r,           y.theta + h * k.theta,
                         y.phi + h * k.phi,       y.dr + h * k.dr,
                         y.dtheta + h * k.dtheta, y.dphi + h * k.dphi};
}

static inline void gs_to_arr(geo_state_t s, double y[6])
{
    y[0] = s.r;
    y[1] = s.theta;
    y[2] = s.phi;
    y[3] = s.dr;
    y[4] = s.dtheta;
    y[5] = s.dphi;
}

static inline geo_state_t arr_to_gs(const double y[6])
{
    return (geo_state_t){y[0], y[1], y[2], y[3], y[4], y[5]};
}

geo_state_t geodesic_rhs(geo_state_t s, double E)
{
    double r = s.r, theta = s.theta;
    double dr = s.dr, dtheta = s.dtheta, dphi = s.dphi;

    double f = 1.0 - RS / r;
    double dt_dL = E / f;
    double st = sin(theta), ct = cos(theta);
    double st_safe = (fabs(st) < 1e-6) ? 1e-6 : st;

    double d2r = -(RS / (2.0 * r * r)) * f * dt_dL * dt_dL +
                 (RS / (2.0 * r * r * f)) * dr * dr +
                 r * (dtheta * dtheta + st * st * dphi * dphi);
    double d2theta = -2.0 * dr * dtheta / r + st * ct * dphi * dphi;
    double d2phi = -2.0 * dr * dphi / r - 2.0 * (ct / st_safe) * dtheta * dphi;

    return (geo_state_t){dr, dtheta, dphi, d2r, d2theta, d2phi};
}

geo_state_t rk2_step(geo_state_t s, double E, double h)
{
    geo_state_t k1 = geodesic_rhs(s, E);
    geo_state_t k2 = geodesic_rhs(gs_axpy(s, 0.5 * h, k1), E);
    return gs_axpy(s, h, k2);
}

geo_state_t rk4_step(geo_state_t s, double E, double h)
{
    geo_state_t k1 = geodesic_rhs(s, E);
    geo_state_t k2 = geodesic_rhs(gs_axpy(s, 0.5 * h, k1), E);
    geo_state_t k3 = geodesic_rhs(gs_axpy(s, 0.5 * h, k2), E);
    geo_state_t k4 = geodesic_rhs(gs_axpy(s, h, k3), E);
    geo_state_t sum =
        gs_add(gs_add(k1, gs_scale(k2, 2.0)), gs_add(gs_scale(k3, 2.0), k4));
    return gs_axpy(s, h / 6.0, sum);
}

static void solve6(double A[6][6], const double b[6], double x[6])
{
    double M[6][7];
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
            M[i][j] = A[i][j];
        M[i][6] = b[i];
    }
    for (int col = 0; col < 6; col++)
    {
        int piv = col;
        double best = fabs(M[col][col]);
        for (int row = col + 1; row < 6; row++)
        {
            if (fabs(M[row][col]) > best)
            {
                best = fabs(M[row][col]);
                piv = row;
            }
        }
        if (piv != col)
        {
            for (int j = 0; j < 7; j++)
            {
                double t = M[col][j];
                M[col][j] = M[piv][j];
                M[piv][j] = t;
            }
        }
        double d = M[col][col];
        if (fabs(d) < 1e-20)
            d = (d < 0.0) ? -1e-20 : 1e-20;
        for (int row = 0; row < 6; row++)
        {
            if (row == col)
                continue;
            double factor = M[row][col] / d;
            for (int j = col; j < 7; j++)
                M[row][j] -= factor * M[col][j];
        }
    }
    for (int i = 0; i < 6; i++)
        x[i] = M[i][6] / M[i][i];
}

geo_state_t rosenbrock_step(geo_state_t s, double E, double h)
{
    double y[6];
    gs_to_arr(s, y);

    double f0[6];
    gs_to_arr(geodesic_rhs(s, E), f0);
    double J[6][6];
    for (int j = 0; j < 6; j++)
    {
        double yp[6];
        for (int i = 0; i < 6; i++)
            yp[i] = y[i];
        double eps = 1e-6 * (fabs(y[j]) + 1e-6);
        yp[j] += eps;
        double fp[6];
        gs_to_arr(geodesic_rhs(arr_to_gs(yp), E), fp);
        for (int i = 0; i < 6; i++)
            J[i][j] = (fp[i] - f0[i]) / eps;
    }
    double A[6][6];
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 6; j++)
            A[i][j] = (i == j ? 1.0 : 0.0) - h * J[i][j];

    double k[6];
    solve6(A, f0, k);

    double yn[6];
    for (int i = 0; i < 6; i++)
        yn[i] = y[i] + h * k[i];
    return arr_to_gs(yn);
}

geo_state_t integ_step(geo_state_t s, double E, double h, integ_scheme_t scheme)
{
    switch (scheme)
    {
    case SCHEME_RK2:
        return rk2_step(s, E, h);
    case SCHEME_ROSENBROCK:
        return rosenbrock_step(s, E, h);
    case SCHEME_RK4:
    default:
        return rk4_step(s, E, h);
    }
}
