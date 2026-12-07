/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef float f32;

struct V { f32 x, y; };
struct __attribute__((packed)) PV { f32 x, y; };
struct Poly { int n; V pts[1]; };
struct Result { int kind; PV pos; int vertex; };
struct State { int kind; PV pos; int hits, index, edge, vertex; f32 distance; f32 angle; };

extern "C" float func_003C9050(Result *, V *, V *, int, int, V *, V *, float);
extern "C" float func_0059D2A0(float);

static inline f32 sqrt_s(f32 x)
{
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* Clips the segment from->to against every edge of the polygon and records the nearest crossing
 * (point, distance, crossing angle in degrees, edge) in the state. */
extern "C" float func_003C9298(Poly *p, int index, V *from, V *to, State *s)
{
    V hit;
    PV pos;
    Result r;
    f32 minx = from->x, maxx = to->x;
    f32 miny = from->y, maxy = to->y;
    int i, cur, prev, ok;
    V *a, *b;

    f32 t = minx;
    if (maxx < minx) {
        minx = maxx;
        maxx = t;
    }
    t = miny;
    if (maxy < miny) {
        miny = maxy;
        maxy = t;
    }

    a = &p->pts[0];
    cur = 0;
    prev = p->n - 1;
    b = (V *)((char *)p + p->n * 8 - 4);
    for (i = 0; i < p->n; i++, b = a, prev = cur, a++, cur++) {
        ok = 1;
        if (maxx < b->x && maxx < a->x)
            ok = 0;
        if (b->x < minx && a->x < minx)
            ok = 0;
        if (maxy < b->y && maxy < a->y)
            ok = 0;
        if (b->y < miny && a->y < miny)
            ok = 0;
        if (!ok)
            continue;

        ok = 1;
        f32 ex = a->x - b->x;
        f32 ey = a->y - b->y;
        f32 sx = to->x - from->x;
        f32 sy = to->y - from->y;
        f32 ox = from->y - b->y;
        /* The two side values are reused for both straddle tests (one pair of variables). */
        f32 c0, c1;
        c0 = ox * ex + (b->x - from->x) * ey;
        c1 = (to->y - b->y) * ex + (b->x - to->x) * ey;
        if (c0 * c1 >= 0.0f)
            ok = 0;
        c1 = (a->y - from->y) * sx + (from->x - a->x) * sy;
        c0 = (b->y - from->y) * sx + (from->x - b->x) * sy;
        if (c0 * c1 >= 0.0f)
            ok = 0;
        if (!ok)
            continue;

        f32 x, y;
        if (ex == 0.0f) {
            f32 m2 = sy / sx;
            if (sx == 0.0f)
                continue;
            x = b->x;
            y = x * m2 + from->y - from->x * m2;
        } else if (sx == 0.0f) {
            f32 m1 = ey / ex;
            x = from->x;
            y = x * m1 + b->y - b->x * m1;
        } else {
            f32 m1 = ey / ex;
            f32 m2 = sy / sx;
            if (m1 == m2)
                continue;
            x = (ox - from->x * m2 + b->x * m1) / (m1 - m2);
            y = x * m1 + b->y - b->x * m1;
        }
        hit.x = x;
        hit.y = y;
        f32 dx = x - from->x;
        f32 dy = y - from->y;
        f32 dist = sqrt_s(dx * dx + dy * dy);
        if (s->hits && s->distance < dist)
            continue;

        f32 dot = ex * sx + ey * sy;
        f32 len1 = ex * ex + ey * ey;
        f32 len2 = sx * sx + sy * sy;
        if (len1 <= 0.0f)
            continue;
        if (len2 <= 0.0f)
            continue;
        len1 = sqrt_s(len1);
        len2 = sqrt_s(len2);
        f32 cosine = __builtin_fabsf(dot / (len1 * len2));
        f32 angle = ((0x1.921fb4p+0f - func_0059D2A0(cosine)) * 180.0f) / 0x1.921fb4p+1f;
        func_003C9050(&r, b, a, prev, cur, &hit, to, cosine);
        int kind = r.kind;
        pos = r.pos;
        int vertex = r.vertex;
        s->kind = kind;
        s->pos.x = pos.x;
        s->pos.y = pos.y;
        s->hits = 1;
        s->vertex = vertex;
        s->distance = dist;
        s->angle = angle;
        s->index = index;
        s->edge = i;
    }
    return 0.0f;
}
