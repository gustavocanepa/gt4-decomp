/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Point { float x, y; };
struct Skip { char pad[0x10]; int polygon, edge; };
extern "C" int func_003C9C38(int *arg0, int arg1, Point *arg2, Skip *arg3) {
    int n = arg0[0];
    Point *p, *q, *lo, *hi;
    int i;
    int inside;
    q = (Point *)((char *)arg0 + 4);
    i = 0;
    inside = 0;
    p = (Point *)((char *)arg0 + n * 8 - 4);
    if (n > 0) {
        do {
            if (arg1 != arg3->polygon || i != arg3->edge) {
                if (p->y != q->y) {
                    if (p->y < q->y) { lo = p; hi = q; } else { lo = q; hi = p; }
                    if (lo->y <= arg2->y) {
                        if (arg2->y < hi->y) {
                            float cr = ((arg2->x - lo->x) * (hi->y - lo->y)) - ((arg2->y - lo->y) * (hi->x - lo->x));
                            if (0.0f < cr) inside ^= 1;
                        }
                    }
                }
            }
            i++;
            p = q;
            q++;
        } while (i < arg0[0]);
    }
    return inside;
}
