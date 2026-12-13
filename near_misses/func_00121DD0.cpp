/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (goto loop; max set after the guard to pin s5; redundant span > 1000 guard; unit alias of step). Rewritten naturally it is 128 of 139 instructions off. Not part of the build. */
/* Draws one row of a graph view as a polyline: takes the visible sample range from the view's left/right edges
 * (thinned so that at most about 1000 samples are drawn), sets the colour, and maps each sample through value()
 * to y = value * scale + base. Points go into a 64-point buffer that is flushed through func_004A6C58, keeping the
 * last point so that the line continues. The 2-D point array and the goto loop give the original's address adds and
 * keep sp+4 out of a saved register; the buffer size is a local set after the guard, as the original keeps it in s5. */
typedef int s32;
typedef float f32;

struct Sample { char data[8]; };
struct Grid {
    Sample samples[2][0x4000];   /* 0x00000 */
    s32 count[2];                /* 0x40000 */
    f32 step;                    /* 0x40008 */
};
struct View {
    char pad0[0x2B4];
    Grid *grid;
    char pad2b8[0x2D4 - 0x2B8];
    f32 left;
    char pad2d8[4];
    f32 right;
};
struct Row { char pad[0x1D0]; s32 hidden; };
typedef f32 (*SampleFn)(Sample *);

extern "C" s32 func_001236A0(View *view);
extern "C" Row *func_00123500(s32 row);
extern "C" void func_004AB2B0(s32 color);
extern "C" void func_004A6C58(f32 (*pts)[2], s32 n);

extern "C" void func_00121DD0(View *view, s32 row, SampleFn value, s32 color, f32 base, f32 scale)
{
    f32 pts[64][2];
    if (!func_001236A0(view)) return;
    if (func_00123500(row)->hidden) return;
    Grid *g = view->grid;
    f32 step = g->step;
    f32 inv = 1.0f / step;
    s32 n = g->count[row];
    s32 lo = (s32)(view->left * inv) - 1;
    if (lo < 0) lo = 0;
    s32 hi = (s32)(view->right * inv) + 1;
    if (!(hi < n)) hi = n - 1;
    f32 x0 = lo * step;
    f32 x1 = hi * step;
    if (view->right < x0 || x1 < view->left) return;
    s32 k = 1;
    s32 span = hi - lo;
    if (span > 1000) {
        f32 unit = step;
        do {
            k++;
            step += unit;
        } while (span / k > 1000);
    }
    func_004AB2B0(color);
    Sample *s = g->samples[row];
    s32 cnt = 0;
    f32 x = x0;
    s32 j = lo;
    s32 max;
    if (j > hi) goto done;
    max = 64;
loop: {
        f32 y = value(&s[j]) * scale + base;
        pts[cnt][0] = x;
        pts[cnt][1] = y;
        cnt++;
        if (cnt == max) {
            func_004A6C58(pts, 64);
            cnt = 1;
            pts[0][0] = x;
            pts[0][1] = y;
        }
        x += step;
        j += k;
        if (j <= hi) goto loop;
    }
done:
    if (cnt >= 2) func_004A6C58(pts, cnt);
}
