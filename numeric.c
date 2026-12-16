#include <math.h>
#include "numeric.h"

#define EPSILON 1e-9

bool nearly_equal(double a, double b)
{
	return fabs(a - b) <= EPSILON;
}