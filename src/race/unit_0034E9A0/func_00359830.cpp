#include "gt4/wheel_response.h"

extern "C" float func_00359830(WheelResponseCurve *t, float x)
{
    float *xs = t->x;
    unsigned last = t->count - 1;
    float a = xs[0];
    float b = xs[last];
    if (x <= a) return t->y[0];
    if (b <= x) return t->y[last];
    unsigned i = 1;
    while (i < last) {
        if (x < xs[i]) break;
        i++;
    }
    a = xs[i - 1];
    b = xs[i];
    float y0 = t->y[i - 1];
    return y0 + ((x - a) * (t->y[i] - y0)) / (b - a);
}
