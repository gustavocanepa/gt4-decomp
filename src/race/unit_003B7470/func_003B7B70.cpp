/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Vec3 { float x, y, z; };

/* One entry of the list walked by func_00397BA0 (0x20 bytes): a probe index, a position and an axis. */
struct Source {
    int probe;
    Vec3 pos;
    Vec3 axis;
    int unk1C;
};

struct Hit {
    Vec3 pos;
    float dist;
    int flag;
    Source *src;
};

struct Probe {
    char pad0[0x10];
    float f10;
    char pad14[4];
    float f18;
    char pad1C[0x28 - 0x1C];
    float f28;
    float f2C;
    char pad30[0x3C - 0x30];
};

struct World {
    char pad0[0xA30];
    int skip;
    char padA34[0x1848 - 0xA34];
    int count;
    Hit hits[100];
    char pad[0x222C - 0x184C - 100 * 0x18];
    Probe probes[1];
};

extern "C" int func_003B7C98(World *w, Vec3 *view, Vec3 *screen, Vec3 *in, float radius, float near);
extern "C" float func_003B7DD8(World *w, Vec3 *view, Vec3 *axis, float power);
extern "C" int func_003B7EE8(World *w, Vec3 *screen, float x, float y);

extern "C" void func_003B7B70(World *w, Source *src)
{
    Vec3 a;
    Vec3 b;

    if (w->count < 100) {
        Hit *h = &w->hits[w->count];
        Probe *p = &w->probes[src->probe];
        if (func_003B7C98(w, &a, &b, &src->pos, p->f10, p->f28)) {
            float d = func_003B7DD8(w, &a, &src->axis, p->f18);
            if (d < 0.0f)
                h->flag = 0;
            else if (w->skip)
                h->flag = 1;
            else
                h->flag = func_003B7EE8(w, &b, 1.0f, p->f2C);
            h->pos.x = a.x;
            h->pos.y = a.y;
            h->pos.z = a.z;
            h->dist = d;
            h->src = src;
            w->count++;
        }
    }
}
