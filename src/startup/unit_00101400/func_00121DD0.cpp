/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Draws one row of a graph view as a polyline: takes the visible sample range from the view's left/right edges,
 * thins it with a stride k so that the visible range has at most 1000 sample intervals (the x step grows with it), sets the colour,
 * and maps each sample through value() to y = value * scale + base. Points go into a 64-point buffer; when it is
 * full it is drawn through func_004A6C58 and restarted with the current point, so that the line continues. */
#include "graph_view.h"

extern "C" s32 func_001236A0(GraphView *view, s32 row);
extern "C" GraphRow *func_00123500(s32 row);
extern "C" void func_004AB2B0(float *color);
extern "C" void func_004A6C58(f32 (*pts)[2], s32 n);

extern "C" void func_00121DD0(GraphView *view, s32 row, GraphSampleFn value, GraphColor *color, f32 base, f32 scale)
{
    f32 pts[64][2];
    if (!func_001236A0(view, row)) return;
    if (func_00123500(row)->hidden) return;
    GraphGrid *g = view->grid;
    f32 step = g->step;
    f32 inv = 1.0f / step;
    s32 n = g->count[row];
    s32 lo = (s32)(view->left * inv) - 1;
    if (lo < 0) lo = 0;
    s32 hi = (s32)(view->right * inv) + 1;
    if (hi >= n) hi = n - 1;
    f32 x0 = lo * step;
    f32 x1 = hi * step;
    if (view->right < x0 || x1 < view->left) return;
    s32 span = hi - lo;
    s32 k = 1;
    if (span > 1000) {
        do {
            k++;
            step += g->step;
        } while (span / k > 1000);
    }
    func_004AB2B0(color->rgba);
    GraphSample *s = g->samples[row];
    s32 cnt = 0;
    f32 x = x0;
    for (s32 j = lo; j <= hi; j += k) {
        f32 y = value(&s[j]) * scale + base;
        pts[cnt][0] = x;
        pts[cnt][1] = y;
        cnt++;
        if (cnt == 64) {
            func_004A6C58(pts, cnt);
            /* start the next buffer with the last point */
            cnt = 0;
            pts[cnt][0] = x;
            pts[cnt][1] = y;
            cnt++;
        }
        x += step;
    }
    if (cnt >= 2) func_004A6C58(pts, cnt);
}
