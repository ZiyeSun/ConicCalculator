#include "ellipse.h"
#include <math.h>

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

bool ellipse_inside(Point pt, Ellipse e1)
{
    double radians = e1.angle * M_PI / 180.0;
    double dx = pt.x - e1.center.x;
    double dy = pt.y - e1.center.y;

    double local_x = dx * cos(radians) + dy * sin(radians);
    double local_y = dx * -sin(radians) + dy * cos(radians);

    if (pow(local_x, 2) / pow(e1.a, 2)
        + pow(local_y, 2) / pow(e1.b, 2) <= 1)
    {
        return true;
    }

    return false;
}

double ellipse_boundary_distance(Point pt, Ellipse e1)
{
    double dis[MAX_DEGREES];
    double min_dis;
    double radians_angle = e1.angle * M_PI / 180.0;

    for (int i = 0; i < MAX_DEGREES; i++)
    {
        double t = 2.0 * M_PI * i / MAX_DEGREES;

        double qx = e1.center.x
                  + e1.a * cos(t) * cos(radians_angle)
                  - e1.b * sin(t) * sin(radians_angle);

        double qy = e1.center.y
                  + e1.a * cos(t) * sin(radians_angle)
                  + e1.b * sin(t) * cos(radians_angle);

        dis[i] = sqrt((qx - pt.x) * (qx - pt.x)
                    + (qy - pt.y) * (qy - pt.y));
    }

    min_dis = dis[0];

    for (int j = 1; j < MAX_DEGREES; j++)
    {
        if (dis[j] < min_dis)
        {
            min_dis = dis[j];
        }
    }

    return min_dis;
}
