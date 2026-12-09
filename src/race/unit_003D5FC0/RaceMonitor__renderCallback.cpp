/* compiler: ee-gcc2.96-no-strict-aliasing */
/* RaceMonitor::renderCallback(PGLRender&, const std::string&, const ExtRenderShape&): draws one named shape of
 * the race monitor layout. The shape name is compared with six literals; the last character of the callback
 * string ('0'..'9') picks the player slot. Branches: a gauge copied into the shape rectangle; a segmented bar
 * (segment count from a virtual call, one colour per segment, the selected one highlighted in the lower 20%);
 * two sprite draws (per-slot or current); a render-to-texture view drawn with UVs scaled by the next power of
 * two (plzcw); the tire-wear and fuel meters placed at fixed offsets with the current colour's alpha. */
typedef unsigned int u32;
struct VEntry { short delta; short index; void *fn; };
struct Owner { char pad[0x10140]; VEntry *vptr; };
struct Str { char *p; };
struct PStr { char *p; const char *c_str() const { return p; } };
struct Shape { float x0, y0, x1, y1; PStr name; };
struct Gauge { char pad[0x1C]; float x0, y0, x1, y1; };
struct Meter { char pad[0xC]; float alpha; char pad10[0x10]; float f20, f24; };
struct Car { char pad[0x18]; int handle; };
struct Ctx { int f0, f4; char pad[0x38]; };
struct Img { char pad[0x10]; int x10, x14, x18, x1C; char pad20[0x20]; };
struct Frame { char pad[0x28]; int f28; char pad2C[0x10]; };
struct Self {
    char pad0[0xC];
    void *ctx;
    Owner *owner;
    char *slots;
    char pad18[0x64 - 0x18];
    int cur;
    int sub[10];
    char pad90[0xC0 - 0x90];
    int idx[10];
    char padE8[0xDC - 0xE8 + 0x100];
};
extern "C" {
int func_0057F238(const char *, const char *);
void func_0042DC90(Gauge *, unsigned *);
void func_0042E160(Gauge *);
void func_004A1638(u32);
void func_004A2808(signed char, float);
void func_004AA168(u32);
void RaceDisplayUtil__fillRectangle(float, float, float, float);
void func_00393790(void *, int, float, float, float, float, float);
void pglPushAttrib(int);
u32 pglGetColor1ui(void);
void func_004A7CA0(int *, int *, int *, int *);
void func_004A7CE0(int *, int *, int *, int *);
void func_00105250(Ctx *);
void func_001053F8(Ctx *, int);
void func_00105460(Ctx *, int, int);
void func_001054A0(Ctx *, int);
void func_001054D8(Ctx *, int, int, int, int);
int func_001052E0(Img *, int, int, int);
void func_003BF268(void *, Img *, void *, int);
void func_001056A0(Ctx *);
void func_00105728(Img *);
void func_003AF6E0(float, float, float, float, float, float, float, float);
void func_004A5688(void);
void func_00105280(void *, int);
void RaceDisplayObjectBase__setLocation(Meter *, int, int);
Car *RaceMonitor__get_player_car(Self *);
void RaceMonitor__set_tire_wear_color(Self *, Meter *, int);
int func_00354E38(int);
float func_00354E60(int);
float func_00354E58(int);
void RaceTireWearDisplay__render_main(Meter *, Ctx *);
void RaceFuelMeter__render_main(Meter *, Ctx *);
}
extern char D_006A3300[];
extern char D_006A3308[];
extern char D_006A3310[];
extern char D_006A3318[];
extern char D_006A3328[];
extern char D_006A3330[];
extern char D_0061850C[];

static inline char lastc(const Str &s)
{
    int n = ((int *)s.p)[-4];
    int pos = n - 1;
    if (pos == n) return 0;
    return s.p[pos];
}
static inline void setRect(Gauge *g, float x0, float y0, float x1, float y1)
{
    g->x0 = x0;
    g->y0 = y0;
    g->x1 = x1;
    g->y1 = y1;
}
static inline u32 pow2(u32 n)
{
    u32 z;
    __asm__("plzcw %0, %1" : "=r"(z) : "r"(n - 1));
    return 1u << ((z & 31) ^ 31);
}
static inline int frameValue(void)
{
    Frame *frames = (Frame *)D_0061850C;
    return frames[*(int *)(D_0061850C + 0x78)].f28;
}

extern "C" void RaceMonitor__renderCallback(Self *self, void *render, const Str &name, const Shape *shape)
{
    int a, b, cc, d, e, f, g, h;
    if (func_0057F238(D_006A3300, shape->name.c_str()) == 0) {
        char c = lastc(name);
        Gauge *g = (Gauge *)((char *)self + 0x12B4);
        func_0042DC90(g, (unsigned *)((char *)self + 0x12E0) + *((c - '0') + self->idx) * 4);
        setRect(g, shape->x0, shape->y0, shape->x1, shape->y1);
        func_0042E160(g);
        func_004A1638(6);
        func_004A2808(0x44, 0.0f);
    } else if (func_0057F238(D_006A3308, shape->name.c_str()) == 0) {
        char c = lastc(name);
        Owner *o = self->owner;
        int k = *((c - '0') + self->idx);
        int i = 0;
        VEntry *e = (VEntry *)((char *)o->vptr + 0x150);
        int n = ((int (*)(void *))e->fn)((char *)o + e->delta);
        float x0 = shape->x0;
        float w = shape->x1 - x0;
        float y0 = shape->y0;
        float y1 = shape->y1;
        if (n > 0) {
            float fn = n;
            unsigned char *sel = (unsigned char *)(k + (int)self) + 0xDC;
            int *col = (int *)((char *)self + k * 64 + 0x118);
            float step = w / fn;
            do {
                float a = x0 + w * i / fn;
                func_004AA168(*col++);
                float b = a + step;
                RaceDisplayUtil__fillRectangle(a, y0, b, y1);
                if (i == *sel) {
                    func_004AA168(0x80C8C8C8);
                    RaceDisplayUtil__fillRectangle(a, y0 + (y1 - y0) * 0x1.999998p-1f, b, y1);
                }
                i++;
            } while (i < n);
        }
    } else if (func_0057F238(D_006A3310, shape->name.c_str()) == 0) {
        char c = lastc(name);
        func_00393790(self->slots + self->sub[c - '0'] * 8, 1, shape->x0, shape->y0, shape->x1, shape->y1, 1.0f);
    } else if (func_0057F238(D_006A3318, shape->name.c_str()) == 0) {
        func_00393790(self->slots + self->cur * 8, 0, shape->x0, shape->y0, shape->x1, shape->y1, 1.0f);
    } else if (func_0057F238(D_006A3328, shape->name.c_str()) == 0) {
        Ctx ctx;
        Img img;
        pglPushAttrib(0x81);
        func_004A7CA0(&a, &b, &cc, &d);
        func_004A7CE0(&e, &f, &g, &h);
        func_00105250(&ctx);
        func_001053F8(&ctx, a);
        ctx.f4 = b;
        func_00105460(&ctx, cc, d);
        func_001054A0(&ctx, frameValue());
        func_001054D8(&ctx, e, f, g, h);
        func_001052E0(&img, 0, (int)(shape->x1 - shape->x0), (int)(shape->y1 - shape->y0));
        func_003BF268((char *)self + 0x298, &img, self->ctx, self->cur);
        func_001056A0(&ctx);
        func_00105728(&img);
        func_004AA168(0x80FFFFFF);
        u32 sw = img.x10 + img.x18;
        float u = (float)sw / (float)pow2(sw);
        u32 sh = img.x14 + img.x1C;
        float v = (float)sh / (float)pow2(sh);
        func_003AF6E0(shape->x0, shape->y0, shape->x1, shape->y1, 0.0f, 0.0f, u, v);
        func_004A5688();
        func_00105280(&img, 2);
        func_00105280(&ctx, 2);
    } else if (func_0057F238(D_006A3330, shape->name.c_str()) == 0) {
        Ctx ctx;
        pglPushAttrib(0x81);
        float ac = (float)((pglGetColor1ui() >> 24) & 0xFF);
        float alpha = 0.0078125f;
        alpha = ac * alpha;
        Meter *tire = (Meter *)((char *)self + 0x328);
        Meter *fuel = (Meter *)((char *)self + 0x300);
        int x = (int)shape->x0;
        int y = (int)shape->y0;
        RaceDisplayObjectBase__setLocation(tire, x + 0xC, y + 0xA);
        tire->alpha = alpha;
        int car = RaceMonitor__get_player_car(self)->handle;
        RaceMonitor__set_tire_wear_color(self, tire, car);
        RaceDisplayObjectBase__setLocation(fuel, x + 0x3C, y + 0x2C);
        int r = func_00354E38(car);
        if (!r) alpha *= 0.25f;
        fuel->alpha = alpha;
        if (r) {
            fuel->f20 = func_00354E60(car);
            fuel->f24 = func_00354E58(car);
        }
        func_004A7CA0(&h, &g, &f, &e);
        func_004A7CE0(&d, &cc, &b, &a);
        func_00105250(&ctx);
        func_001053F8(&ctx, h);
        ctx.f4 = g;
        func_00105460(&ctx, f, e);
        func_001054A0(&ctx, frameValue());
        func_001054D8(&ctx, d, cc, b, a);
        RaceTireWearDisplay__render_main(tire, &ctx);
        RaceFuelMeter__render_main(fuel, &ctx);
        func_004A5688();
        func_00105280(&ctx, 2);
    }
}
