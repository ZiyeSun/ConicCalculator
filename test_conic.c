#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "ellipse.h"
#include "numeric.h"

#define CIRCUMFERENCE_TOLERANCE 1e-3


static const Ellipse e1 = {{0, 0}, 1, 1, 0};
static const Ellipse e2 = {{0, 0}, 5, 3, 0};
static const Ellipse e3 = {{10, 20}, 5, 3, 90};
static const Ellipse e4 = {{-5, -10}, 10, 6, 45};
static const Ellipse e5 = {{0, 0}, 10, 1, 30};

static const Point p3 = {2, 0};
static const Point p6 = {8, 0};
static const Point p9 = {10, 27};


static void test_area(void)
{	
	assert(nearly_equal(ellipse_area(e1), M_PI));
	assert(nearly_equal(ellipse_area(e2), 15 * M_PI));
	assert(nearly_equal(ellipse_area(e3), 15 * M_PI));
	assert(nearly_equal(ellipse_area(e4), 60 * M_PI));
	assert(nearly_equal(ellipse_area(e5), 10 * M_PI));

	printf("Area tests passed.\n");
}

static void test_eccentricity(void)
{
	assert(nearly_equal(ellipse_eccentricity(e1), 0));
	assert(nearly_equal(ellipse_eccentricity(e2), 0.8));
	assert(nearly_equal(ellipse_eccentricity(e3), 0.8));
	assert(nearly_equal(ellipse_eccentricity(e4), 0.8));
	assert(nearly_equal(ellipse_eccentricity(e5), 0.9949874371));

	printf("Eccentricity tests passed.\n");
}

static void test_circumference(void)
{
	assert(fabs(ellipse_circumference(e1) - 6.283185) / 6.283185 < CIRCUMFERENCE_TOLERANCE);
	assert(fabs(ellipse_circumference(e2) - 25.5269988634) / 25.5269988634 < CIRCUMFERENCE_TOLERANCE);
	assert(fabs(ellipse_circumference(e3) - 25.5269988634) / 25.5269988634 < CIRCUMFERENCE_TOLERANCE);
	assert(fabs(ellipse_circumference(e4) - 51.0539977268) / 51.0539977268 < CIRCUMFERENCE_TOLERANCE);
	assert(fabs(ellipse_circumference(e5) - 40.6397418010) / 40.6397418010 < CIRCUMFERENCE_TOLERANCE);

	printf("Circumference tests passed.\n");
}

static void test_point_position(void)
{
	//for ellipse 1
	Point p1 = {0, 0};
	Point p2 = {1, 0};
	
	assert(position(p1, e1) == INSIDE);
	assert(position(p2, e1) == ON_BOUNDARY);
	assert(position(p3, e1) == OUTSIDE);

	//for ellipse 2
	Point p4 = {2, 1};
	Point p5 = {5, 0};
	
	assert(position(p4, e2) == INSIDE);
	assert(position(p5, e2) == ON_BOUNDARY);
	assert(position(p6, e2) == OUTSIDE);

	//for ellipse 3
	Point p7 = {10, 24};
	Point p8 = {10, 25};
	
	assert(position(p7, e3) == INSIDE);
	assert(position(p8, e3) == ON_BOUNDARY);
	assert(position(p9, e3) == OUTSIDE);

	//for ellipse 4
	Point p10 = {-5, -10};
	Point p11 = {20, 20};
	Point p12 = {-5 + 5 * sqrt(2), -10 + 5 * sqrt(2)};
	assert(position(p10, e4) == INSIDE);
	assert(position(p11, e4) == OUTSIDE);
	assert(position(p12, e4) == ON_BOUNDARY);

	//for ellipse 5
	Point p13 = {0, 0};
	Point p14 = {20, 20};
	Point p15 = {5 * sqrt(3), 5};
	assert(position(p13, e5) == INSIDE);
	assert(position(p14, e5) == OUTSIDE);
	assert(position(p15, e5) == ON_BOUNDARY);

	printf("Point position tests passed.\n");
}

static void test_shortest_boundary(void)
{
	Ellipse e6 = {{0, 0}, 100, 100, 0};

	Point p16 = {4.8, 6.4};
	Point p17 = {100, 0.87};

	assert(nearly_equal(ellipse_boundary_distance(p3, e1), 1));
	assert(nearly_equal(ellipse_boundary_distance(p6, e2), 3));
	assert(nearly_equal(ellipse_boundary_distance(p9, e3), 2));
	assert(nearly_equal(ellipse_boundary_distance(p16, e2),hypot(1.8, 4.0)));
	assert(nearly_equal(ellipse_boundary_distance(p17, e6),hypot(100, 0.87) - 100));

	printf("Shortest boundary tests passed.\n");
}

int main(void)
{
	test_area();
	test_eccentricity();
	test_circumference();
	test_point_position();
	test_shortest_boundary();

	printf("Passed all the tests.\n");

	return 0;
}
