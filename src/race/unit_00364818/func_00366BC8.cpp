/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "gt4/wheel_response.h"

extern "C" int func_00359A38(char *, int, float *, float *, int, int);
extern "C" int func_00366BC8(WheelResponseTable *self, PackedWheelResponse *d, int flag, float sa, float sb, float sc){
    char *sub = (char *)&self->second;
    float *x = self->secondX;
    float *y = self->secondY;
    int i;
    unsigned char *r1 = d->tail.curvePoints[2], *l0 = d->curvePoints[2], *r0 = d->tail.curvePoints[1], *l1 = d->tail.curvePoints[0];
    int n = d->negativeCount, m = d->positiveCount;
    for (i = 0; i < n; i++) {
        x[i] = -(float)l0[n - 1 - i] * sa;
        y[i] = (float)l1[n - 1 - i] * sb;
    }
    for (i = 0; i < m; i++) {
        x[n + i] = (float)r0[i] * sa;
        y[n + i] = (float)r1[i] * sc;
    }
    return func_00359A38(sub, n + m, x, y, flag ? 2 : 0, 0);
}
