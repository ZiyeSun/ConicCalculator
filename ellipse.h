#ifndef ELLIPSE_H
#define ELLIPSE_H

#include <stdbool.h>
#include "point.h"

typedef struct Ellipse
{
    Point center;
    double a;
    double b;
    double angle;
} Ellipse;

typedef enum PointPosition
{
    INSIDE,
    ON_BOUNDARY,
    OUTSIDE
} PointPosition;

double ellipse_area(Ellipse e1);

double ellipse_eccentricity(Ellipse e1);

double ellipse_circumference(Ellipse e1);

PointPosition position(Point pt, Ellipse e1);

double ellipse_boundary_distance(Point pt, Ellipse e1);

#endif