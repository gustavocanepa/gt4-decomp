#include "gt4/wheel_response.h"

extern "C" void func_00359A38(void *out, int n, float *a, float *b, int mode, int extra);

extern "C" void func_00366B28(WheelResponseTable *dst, PackedWheelResponse *src, int flag, float sa, float sb)
{
    unsigned char *ib = src->curvePoints[1];
    float *oa = dst->firstX;
    void *rest = &dst->first;
    unsigned char *ia = src->curvePoints[0];
    float *ob = dst->firstY;
    int n = src->pointCount;
    int i;
    for (i = 0; i < n; i++) {
        oa[i] = ia[i] * sa;
        ob[i] = ib[i] * sb;
    }
    return func_00359A38(rest, n, oa, ob, flag ? 2 : 0, 0);
}
