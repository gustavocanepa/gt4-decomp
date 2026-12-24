/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "gt4/MotionNameQuery.h"

extern char D_00686BA0[];

MotionNameQuery::MotionNameQuery(const char *n, void *m) : MotionQueryBase()
{
    name = n;
    matrix = m;
    vptr = D_00686BA0;
    cnt = 0;
}
