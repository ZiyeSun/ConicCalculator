#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "ellipse.h"
#include "numeric.h"

#define CIRCUMFERENCE_TOLERENCE 1e-3


int main(void)
{
	Ellipse e1 = {{0, 0}, 1, 1, 0};
    Ellipse e2 = {{0, 0}, 5, 3, 0};
    Ellipse e3 = {{10, 20}, 5, 3, 90};
    Ellipse e4 = {{-5, -10}, 10, 6, 45};
	Ellipse e5 = {{0, 0}, 10, 1, 30};

	Point p1 = {0, 0};
	Point p2 = {1, 0};
	Point p3 = {2, 0};

	Point p4 = {2, 1};
	Point p5 = {5, 0};
	Point p6 = {8, 0};

	Point p7 = {10, 24};
	Point p8 = {10, 25};
	Point p9 = {10, 27};

	Point p10 = {-5, -10};
	Point p11 = {20, 20};
	Point p14 = {-5 + 5 * sqrt(2), -10 + 5 * sqrt(2)};

	Point p12 = {0, 0};
	Point p13 = {20, 20};
	Point p15 = {5 * sqrt(3), 5};

	Point p16 = {4.8, 6.4};
	
//check for the ellipse area, eccentricity and circumference.
	//for ellipse 1
	assert(nearly_equal(ellipse_area(e1), M_PI));
	assert(nearly_equal(ellipse_eccentricity(e1), 0));
	assert(fabs(ellipse_circumference(e1) - 6.283185) / 6.283185 < CIRCUMFERENCE_TOLERENCE);

	//for ellipse 2
	assert(nearly_equal(ellipse_area(e2), 15 * M_PI));
	assert(nearly_equal(ellipse_eccentricity(e2), 0.8));
	assert(fabs(ellipse_circumference(e2) - 25.5269988634) / 25.5269988634 < CIRCUMFERENCE_TOLERENCE);

	//for ellipse 3
	assert(nearly_equal(ellipse_area(e3), 15 * M_PI));
	assert(nearly_equal(ellipse_eccentricity(e3), 0.8));
	assert(fabs(ellipse_circumference(e3) - 25.5269988634) / 25.5269988634 < CIRCUMFERENCE_TOLERENCE);

	//for ellipse 4
	assert(nearly_equal(ellipse_area(e4), 60 * M_PI));
	assert(nearly_equal(ellipse_eccentricity(e4), 0.8));
	assert(fabs(ellipse_circumference(e4) - 51.0539977268) / 51.0539977268 < CIRCUMFERENCE_TOLERENCE);

	//for ellipse 5
	assert(nearly_equal(ellipse_area(e5), 10 * M_PI));
	assert(nearly_equal(ellipse_eccentricity(e5), 0.9949874371));
	assert(fabs(ellipse_circumference(e5) - 40.6397418010) / 40.6397418010 < CIRCUMFERENCE_TOLERENCE);

//check for the position of the point and the ellipse
	//for ellipse 1
	assert(position(p1, e1) == INSIDE);
	assert(position(p2, e1) == ON_BOUNDARY);
	assert(position(p3, e1) == OUTSIDE);

	//for ellipse 2
	assert(position(p4, e2) == INSIDE);
	assert(position(p5, e2) == ON_BOUNDARY);
	assert(position(p6, e2) == OUTSIDE);

	//for ellipse 3
	assert(position(p7, e3) == INSIDE);
	assert(position(p8, e3) == ON_BOUNDARY);
	assert(position(p9, e3) == OUTSIDE);

	//for ellipse 4
	assert(position(p10, e4) == INSIDE);
	assert(position(p11, e4) == OUTSIDE);
	assert(position(p14, e4) == ON_BOUNDARY);

	//for ellipse 5
	assert(position(p12, e5) == INSIDE);
	assert(position(p13, e5) == OUTSIDE);
	assert(position(p15, e5) == ON_BOUNDARY);

//chech for the shortest boundary distance
	assert(nearly_equal(ellipse_boundary_distance(p3, e1), 1));
	assert(nearly_equal(ellipse_boundary_distance(p6, e2), 3));
	assert(nearly_equal(ellipse_boundary_distance(p16, e2), hypot(1.8, 4.0)));
	assert(nearly_equal(ellipse_boundary_distance(p9, e3), 2));

	printf("Pass all 34 cases!\n");


return 0;
}