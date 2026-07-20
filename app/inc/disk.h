#ifndef DISK_H_
#define DISK_H_

#include "linear.h"

/*
 * Эмиссионный цвет аккреционного диска по радиусу пересечения.
 * Внутренний край (r1) - горячее/ярче, внешний (r2) - холоднее/тусклее.
 */
vec3_t disk_color(double radius, double r1, double r2);

#endif /* DISK_H_ */
