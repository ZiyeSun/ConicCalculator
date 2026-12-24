#include "ellipse.h"
#include <math.h>
#include "numeric.h"

#define MAX_DEGREES 360

double ellipse_area(Ellipse e1)
{
    return M_PI * e1.a * e1.b;
}

double ellipse_eccentricity(Ellipse e1)
{
    return sqrt(((e1.a - e1.b) / e1.a) * (1 + e1.b / e1.a));
}

double ellipse_circumference(Ellipse e1)
{
    double ratio;
    double h;

    ratio = (e1.a - e1.b) / (e1.a + e1.b);
    h = ratio *ratio;

    return M_PI * (e1.a + e1.b) * (1 + (3 * h) / (10 + sqrt(4 - 3 * h)));
}

PointPosition position(Point pt, Ellipse e1)
{
    double radians = e1.angle * M_PI / 180.0;
    double dx = pt.x - e1.center.x;
    double dy = pt.y - e1.center.y;

    double local_x = dx * cos(radians) + dy * sin(radians);
    double local_y = dx * -sin(radians) + dy * cos(radians);

    double D = hypot(local_x / e1.a, local_y / e1.b);

    if (D < 1.0)
    {
        return INSIDE;
    }
    else if (nearly_equal(D, 1.0))
    {
        return ON_BOUNDARY;
    }
    
    return OUTSIDE;  
}

static double ellipse_equation(Ellipse e1, Point p1, double lambda)
{
    double term1 = (e1.a * p1.x) / (e1.a * e1.a + lambda);
    double term2 = (e1.b * p1.y) / (e1.b * e1.b + lambda);

    return term1 * term1 + term2 * term2 - 1;
}

double ellipse_boundary_distance(Point pt, Ellipse e1)
{
    double dis;
    double radians_angle = e1.angle * M_PI / 180.0;
    double lambda;

    double low = 0.0;
    double high = 1.0;

    double dx = pt.x - e1.center.x;
    double dy = pt.y - e1.center.y;

    Point local_pt;

    local_pt.x = dx * cos(radians_angle) + dy * sin(radians_angle);
    local_pt.y = -dx * sin(radians_angle) + dy * cos(radians_angle);
 
    while (ellipse_equation(e1, local_pt, high) > 0)
    {
        high *= 2.0;
    }

    for (int i = 0; i < 100; i++)
    {
        double mid = low + (high - low) / 2.0;

        if (mid == high || mid == low)
        {
            break;
        }
        else if (ellipse_equation(e1, local_pt, mid) > 0)
        {
            low = mid;
        }
        else
        {
            high = mid;
        }
    }

    lambda = low + (high - low) / 2.0;

    double qx = (e1.a * e1.a * local_pt.x) / (e1.a * e1.a + lambda);
    double qy = (e1.b * e1.b * local_pt.y) / (e1.b * e1.b + lambda);

    dis = hypot(qx - local_pt.x, qy - local_pt.y);

    return (dis);
}