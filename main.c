
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#define MAX_NUM 100
#define MAX_DEGREES 360

typedef struct Point
{
    double x, y;
} Point;

typedef struct Ecllipse
{
    Point center;
    double a;
    double b;
    double angle;
} Ecllipse;

typedef struct Area_comparison
{
    int fir, sec;
} Area_comparison;

double Area(Ecllipse e1);
double Eccentricity(Ecllipse e1);
double Circumference(Ecllipse e1);
bool Inside(Point pt, Ecllipse e1);
double shortest_distance_to_boundary(Point pt, Ecllipse e1);

int main(void)
{
    //declare the variables
    int n;
    int max_area_number;
    int max_eccentricity_number;
    Ecllipse ecllipse[MAX_NUM];
    Point query_point;
    Area_comparison comp;
    double eccentricity[MAX_NUM];
    double circumference[MAX_NUM];
    double areas[MAX_NUM];
    double min_dis;
    double dis[MAX_NUM];
    bool inside[MAX_NUM] = {false};

    //ask for n
    printf("Enter the number of ecllipse you wanna enter:\n");

    // FIX 1: allow up to MAX_NUM ellipses
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_NUM)
    {
        printf("Invalid input\n");
        return -1;
    }

    //ask for the information for each ecllipse
    printf("Enter the information for %d ecllipse:\n", n);

    for (int i = 0; i < n; i++)
    {
        if (scanf("%lf%lf%lf%lf%lf",
                  &ecllipse[i].center.x,
                  &ecllipse[i].center.y,
                  &ecllipse[i].a,
                  &ecllipse[i].b,
                  &ecllipse[i].angle) != 5)
        {
            printf("Invalid input\n");
            return -1;
        }

        // FIX 2: check the semi-major and semi-minor axes
        if (ecllipse[i].a <= 0 ||
            ecllipse[i].b <= 0 ||
            ecllipse[i].a < ecllipse[i].b)
        {
            printf("Invalid ellipse parameters\n");
            return -1;
        }
    }

    //ask for the query point from the user
    printf("Enter the x and y coordinare of the query point:\n");

    if (scanf("%lf%lf", &query_point.x, &query_point.y) != 2)
    {
        printf("Invalid input\n");
        return -1;
    }

    //ask for the two ecllipse that the user wanna compare area with
    printf("Enter the number for the ecllipse that you wanna compare area with:\n");

    // FIX 3: check whether the ellipse numbers are valid
    if (scanf("%d%d", &comp.fir, &comp.sec) != 2 ||
        comp.fir < 1 || comp.fir > n ||
        comp.sec < 1 || comp.sec > n)
    {
        printf("Invalid input\n");
        return -1;
    }

    // FIX 4: convert ellipse numbers to array indices
    comp.fir--;
    comp.sec--;

    for (int i = 0; i < n; i++)
    {
        areas[i] = Area(ecllipse[i]);
    }

    for (int i = 0; i < n; i++)
    {
        circumference[i] = Circumference(ecllipse[i]);
    }

    for (int i = 0; i < n; i++)
    {
        eccentricity[i] = Eccentricity(ecllipse[i]);
    }

    //tell which ecllipse has the largest area
    max_area_number = 0;

    for (int i = 0; i < n; i++)
    {
        if (areas[i] >= areas[max_area_number])
        {
            max_area_number = i;
        }
    }

    //tell which ecllipse has the greatest eccentricity
    max_eccentricity_number = 0;

    for (int i = 0; i < n; i++)
    {
        if (eccentricity[i] >= eccentricity[max_eccentricity_number])
        {
            max_eccentricity_number = i;
        }
    }

    //tell the target point is in which ecllipses
    for (int i = 0; i < n; i++)
    {
        if (Inside(query_point, ecllipse[i]))
        {
            inside[i] = true;
        }
    }

    //find the ecllipse that has the shortest boundary distance with the target point
    int count_not_inside = 0;

    for (int i = 0; i < n; i++)
    {
        if (!inside[i])
        {
            dis[count_not_inside] =
                shortest_distance_to_boundary(query_point, ecllipse[i]);

            count_not_inside++;
        }
    }

    if (count_not_inside)
    {
        min_dis = dis[0];

        for (int j = 0; j < count_not_inside; j++)
        {
            if (dis[j] <= min_dis)
            {
                min_dis = dis[j];
            }
        }
    }

    //compare the area of two ecllipse
    int bigger_one = comp.fir;
    int smaller_one = comp.sec;
    bool equal_area = false;

    if (Area(ecllipse[comp.fir]) < Area(ecllipse[comp.sec]))
    {
        bigger_one = comp.sec;
        smaller_one = comp.fir;
    }
    else if (Area(ecllipse[comp.fir]) == Area(ecllipse[comp.sec]))
    {
        equal_area = true;
    }

    //display the output
    for (int i = 0; i < n; i++)
    {
        printf("Ellipse %d: area=%.3lf circumference=%.3lf eccentricity=%.3lf\n",
               i + 1, areas[i], circumference[i], eccentricity[i]);
    }

    // FIX 5: display ellipse numbers starting from 1
    printf("Largest area: ellipse %d\n", max_area_number + 1);
    printf("Greatest eccentricity: ellipse %d\n", max_eccentricity_number + 1);

    printf("Point (%.3lf, %.3lf) is inside:", query_point.x, query_point.y);

    for (int i = 0; i < n; i++)
    {
        if (inside[i])
        {
            printf(" %d", i + 1);
        }
    }

    printf("\n");

    printf("Closest boundary among ellipses not containing the point: ");

    if (count_not_inside == 0)
    {
        printf("none\n");
    }
    else
    {
        for (int i = 0; i < n; i++)
        {
            if (shortest_distance_to_boundary(query_point, ecllipse[i]) == min_dis)
            {
                // FIX 6: display ellipse numbers starting from 1
                printf("ecllipse %d ", i + 1);
            }
        }

        printf("\n");
    }

    // FIX 7: convert array indices back to ellipse numbers
    if (equal_area)
    {
        printf("Ellipse %d has same area with ellipse %d\n",
               comp.fir + 1, comp.sec + 1);
    }
    else
    {
        printf("Ellipse %d has a larger area than ellipse %d\n",
               bigger_one + 1, smaller_one + 1);
    }

    return 0;
}

//define all kinds of functions
double Area(Ecllipse e1)
{
    return M_PI * e1.a * e1.b;
}

double Eccentricity(Ecllipse e1)
{
    return sqrt(1 - pow(e1.b, 2) / pow(e1.a, 2));
}

double Circumference(Ecllipse e1)
{
    // FIX 8: correct the circumference formula
    return M_PI * (3 * (e1.a + e1.b)
           - sqrt((3 * e1.a + e1.b) * (e1.a + 3 * e1.b)));
}

bool Inside(Point pt, Ecllipse e1)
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

double shortest_distance_to_boundary(Point pt, Ecllipse e1)
{
    double dis[MAX_DEGREES];
    double min_dis;
    double radians_angle = e1.angle * M_PI / 180.0;

    for (int i = 0; i < 360; i++)
    {
        double t = 2.0 * M_PI * i / 360.0;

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

    for (int j = 1; j < 360; j++)
    {
        if (dis[j] < min_dis)
        {
            min_dis = dis[j];
        }
    }

    return min_dis;
}
