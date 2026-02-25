#include <math.h>
#include <stdlib.h>

double randd(const double min, const double max)
{
    const double range = max - min;
    const double div = RAND_MAX / range;
    return min + ((double)rand() / div);
}

double uniform_randd(void)
{
    double a = sqrt(3.0);
    return ((double)rand() / RAND_MAX) * 2 * a - a;
}
