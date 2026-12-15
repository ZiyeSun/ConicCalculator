#include <stdio.h>
#include "ellipse.h"

#define MAX_ELLIPSE 100

typedef struct Areacomparison
{
	int fir, sec;
} Areacomparison;

int main(void)
{
    //declare the variables
    int n;
    int max_area_number;
    int max_eccentricity_number;
    Ellipse ellipse[MAX_ELLIPSE];
    Point query_point;
    Areacomparison comp;
    double eccentricity[MAX_ELLIPSE];
    double circumference[MAX_ELLIPSE];
    double areas[MAX_ELLIPSE];
    double min_dis;
    double dis[MAX_ELLIPSE];
    bool inside[MAX_ELLIPSE] = {false};

    //ask for n
    printf("Enter the number of ecllipse you wanna enter:\n");

    // FIX 1: allow up to MAX_NUM ellipses
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_ELLIPSE)
    {
        printf("Invalid input\n");
        return -1;
    }

    //ask for the information for each ecllipse
    printf("Enter the information for %d ecllipse:\n", n);

    for (int i = 0; i < n; i++)
    {
        if (scanf("%lf%lf%lf%lf%lf",
                  &ellipse[i].center.x,
                  &ellipse[i].center.y,
                  &ellipse[i].a,
                  &ellipse[i].b,
                  &ellipse[i].angle) != 5)
        {
            printf("Invalid input\n");
            return -1;
        }

        // FIX 2: check the semi-major and semi-minor axes
        if (ellipse[i].a <= 0 ||
            ellipse[i].b <= 0 ||
            ellipse[i].a < ellipse[i].b)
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
        areas[i] = ellipse_area(ellipse[i]);
    }

    for (int i = 0; i < n; i++)
    {
        circumference[i] = ellipse_circumference(ellipse[i]);
    }

    for (int i = 0; i < n; i++)
    {
        eccentricity[i] = ellipse_eccentricity(ellipse[i]);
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
        if (ellipse_inside(query_point, ellipse[i]))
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
                ellipse_boundary_distance(query_point, ellipse[i]);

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

    if (ellipse_area(ellipse[comp.fir]) < ellipse_area(ellipse[comp.sec]))
    {
        bigger_one = comp.sec;
        smaller_one = comp.fir;
    }
    else if (ellipse_area(ellipse[comp.fir]) == ellipse_area(ellipse[comp.sec]))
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
            if (ellipse_boundary_distance(query_point, ellipse[i]) == min_dis)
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