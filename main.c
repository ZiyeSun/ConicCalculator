#include <stdio.h>
#include <stdbool.h>
#include "ellipse.h"
#include "numeric.h"

#define MAX_ELLIPSE 100

typedef struct Areacomparison
{
	int fir, sec;
} Areacomparison;

int main(void)
{
    //declare the variables
    int n;
    int max_area_number[MAX_ELLIPSE];
    double single_max_area;
    int max_eccentricity_number[MAX_ELLIPSE];
    double single_max_eccentricity;
    Ellipse ellipse[MAX_ELLIPSE];
    Point query_point;
    Areacomparison comp;
    double eccentricity[MAX_ELLIPSE];
    double circumference[MAX_ELLIPSE];
    double areas[MAX_ELLIPSE];
    double dis[MAX_ELLIPSE];
    PointPosition positions[MAX_ELLIPSE];
    int count_max_area = 0;
    int count_max_eccentricity = 0;
    bool found_inside = false;
    bool found_outside = false;
    bool found_onboundary = false;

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

    //tell which ecllipse(s) has the largest area
    single_max_area = areas[0];
    for (int i = 0; i < n; i++)
    {
        if (areas[i] > single_max_area)
        {
            single_max_area = areas[i];
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (nearly_equal(single_max_area, areas[i]))
        {
            max_area_number[count_max_area] = i;
            count_max_area++;
        }
    }

    //tell which ecllipse has the greatest eccentricity
    single_max_eccentricity = eccentricity[0];
    for (int i = 0; i < n; i++)
    {
        if (eccentricity[i] > single_max_eccentricity)
        {
            single_max_eccentricity = eccentricity[i];
        }
    }

    for (int i = 0; i < n; i++)
    {
        if (nearly_equal(single_max_eccentricity, eccentricity[i]))
        {
            max_eccentricity_number[count_max_eccentricity] = i;
            count_max_eccentricity++;
        }
    }

    //declare the relationship between the query point and each ellipse
    //find the ecllipse that has the shortest boundary distance with the target point  
    int closest_indx = -1;
    for (int i = 0; i < n; i++)
    {
        positions[i] = position(query_point, ellipse[i]);

        if (positions[i] == INSIDE)
        {           
            found_inside = true;
        }
        else if ( positions[i] == OUTSIDE)
        {          
            found_outside = true;
        }
        else
        {
            found_onboundary = true;
        }

        if (positions[i] != OUTSIDE)
        {
            continue;
        }

        dis[i] = ellipse_boundary_distance(query_point, ellipse[i]);

        if (closest_indx == -1 || dis[i] < dis[closest_indx])
        {
            closest_indx = i;
        }
    }

    //compare the area of two ecllipse
    int bigger_one = comp.fir;
    int smaller_one = comp.sec;
    bool equal_area = false;

    if (nearly_equal(areas[comp.fir], areas[comp.sec]))
    {
        equal_area = true;
    }
    else if (areas[comp.fir] < areas[comp.sec])
    {
        bigger_one = comp.sec;
        smaller_one = comp.fir;
    }

    //display the output
    for (int i = 0; i < n; i++)
    {
        printf("Ellipse %d: area=%.3lf circumference=%.3lf eccentricity=%.3lf\n",
               i + 1, areas[i], circumference[i], eccentricity[i]);
    }

    // FIX 5: display ellipse numbers starting from 1
    printf("Largest area: ");
    for (int i = 0; i < count_max_area; i++)
    {
        printf("ellipse %d ", max_area_number[i] + 1);
    }
    printf("\n");
    
    printf("Greatest eccentricity: ");
    for (int i = 0; i < count_max_eccentricity; i++)
    {
        printf("ellipse %d ", max_eccentricity_number[i] + 1);
    }
    printf("\n");

    //display the relationship between the point and each ellipse
    printf("Point (%.3lf, %.3lf) is inside: ", query_point.x, query_point.y);
    if (!found_inside)
    {
        printf("none");
    }
    else
    {
        for (int i = 0; i < n; i++)
        {
            if (positions[i] == INSIDE)
            {
                printf("ellipse %d ", i + 1);
            }
        }
    }
    printf("\n");

    printf("Point (%.3lf, %.3lf) is outside: ", query_point.x, query_point.y);
    if (!found_outside)
    {
        printf("none");
    }
    else
    {
        for (int i = 0; i < n; i++)
        {
            if (positions[i] == OUTSIDE)
            {
                printf("ellipse %d ", i + 1);
            }
        }
    }  
    printf("\n");

    printf("Point (%.3lf, %.3lf) is on the boundary of: ", query_point.x, query_point.y);
    if (!found_onboundary)
    {
        printf("none");
    }
    else
    {
        for (int i = 0; i < n; i++)
        {
            if (positions[i] == ON_BOUNDARY)
            {
                printf("ellipse %d ", i + 1);
            }
        }
    }  
    printf("\n");

    printf("Closest boundary among ellipses not containing the point: ");

    if (closest_indx == -1)
    {
        printf("none\n");
    }
    else
    {
        for (int i = 0; i < n; i++)
        {
            if (positions[i] == OUTSIDE && nearly_equal(dis[i], dis[closest_indx]))
            {
                // FIX 6: display ellipse numbers starting from 1
                printf("ellipse %d ", i + 1);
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