/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 12 of 303 instructions differ. Not part of the build.
 * D360 (D359 ruling): func_004A6668 declared void, as its matched definition and three matched
 * callers declare it (the old f32 return gave 3 but is an unfaithful signature); 12 is the clean count.
 * D359 (prototype sweep): func_004A2808 takes signed char and func_004A29A8 unsigned char, as their matched definitions declare (func_004A6668: see D360); equal count.
 *
 * What's left: the projected y value. The original keeps it in $f3 for its whole life (its only three
 * uses are `lwc1 $f3,0x114($sp)`, `neg.s $f20,$f3` and `div.s $f21,$f0,$f3`); this source puts it in
 * $f21, sharing a variable with the quotient `a`. Given its own variable it gets $f2 and z moves to $f3.
 *
 * Why: sched1 issues the z and w loads ahead of y (their chains after the call are longer), so
 * local-alloc gives y $f2 (priority 12000 against z's 6666). To get $f3, y must be allocated by
 * global.c, which needs a second set or death that later disappears.
 *
 * A full match exists but is not used, because it needs a redundant re-read: take `f32 &oy = out.y;`
 * before the loop, then `f32 y = out.y; f32 ny = -y; y = oy;`. The second assignment gives y two sets,
 * so global.c gives it $f3; the reference gets no register, reload turns it into 0x114($sp), and
 * reload_cse deletes the now-identical second load. It assigns a variable the value it already holds
 * only to change register allocation, which counts as dummy code under this project's rules.
 *
 * Natural shapes tried without success: a shared function-scope temporary or two real assignment arms
 * (y would share $f3 with the other value, which the original never does), inline solve/getY helpers
 * (6-12), reference or pointer out-parameters (158-305), struct returns (166-174), and a one-float
 * struct (96: the first use gets $f3, but the second gets $f1 plus a mov.s because w dies first). That
 * last shape would match if the `a` division were scheduled before the ny + w add. */
typedef int s32;
typedef float f32;

struct Tex;
extern "C" void func_00105250(Tex *);
extern "C" void func_00105280(Tex *, s32);
extern "C" void func_00105460(Tex *, s32, s32);
extern "C" void func_00105528(Tex *);
extern "C" void func_001056A0(Tex *) throw();
extern "C" void func_00105728(Tex *) throw();
extern "C" s32 func_00105818(Tex *) throw();

struct Tex {
    s32 unk0;
    s32 format;
    s32 width;
    s32 unkC;
    s32 x, y, w, h;
    char pad20[0x1C];
    Tex() { func_00105250(this); }
};
struct Mtx { f32 m[16]; };
struct Vec {
    f32 x, y, z, w;
};
struct Vec3 { f32 x, y, z; };
struct Vec2 { f32 u, v; };
struct Rect { f32 x, y, w, h; };

extern "C" void func_00216660(Mtx *, Mtx *);
extern "C" void func_00216748(Tex *, Tex *);
extern "C" void func_0049B850(s32, Vec3 *, Vec2 *, s32);
extern "C" void func_004A1638(s32);
extern "C" void func_004A2808(signed char, f32);
extern "C" void func_004A29A8(unsigned char);
extern "C" void func_004A2A10(s32);
extern "C" void func_004A5348(s32);
extern "C" void func_004A53F8();
extern "C" void func_004A5400();
extern "C" void func_004A6668(f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void func_004A74B4(Mtx *);
extern "C" void func_004A7550(Mtx *);
extern "C" void func_004A7698(Mtx *);
extern "C" void func_004A7A00();
extern "C" void func_004A7AA8(Vec *, Vec *);
extern "C" void func_004AA1D8(f32, f32, f32, f32);
extern "C" void func_004AB040(s32);

extern "C" void func_00216988(Tex *self, Rect *rect) {
    func_004A2A10(0);
    func_004A29A8(0);
    func_004AB040(6);
    func_004AB040(4);
    func_004AB040(5);
    func_004A1638(2);
    Tex tex[2];
    s32 n = self->width;
    n += (unsigned)n >> 31;
    s32 w = n >> 1;
    n = func_00105818(self);
    n += (unsigned)n >> 31;
    s32 h = n >> 1;
    Tex *p = tex;
    for (s32 i = 0; i < 2; i++, p++) {
        p->format = self->format;
        func_00105460(p, w, h);
        func_00105528(p);
    }
    f32 half = 0.5f;
    func_00105728(self);
    func_001056A0(&tex[0]);
    f32 off = 0.0f;
    if (self->y + self->h != h) off = half;
    func_004A6668(0.0f, 0.0f, (f32)w, (f32)h, (f32)self->x + half, (f32)self->y + off,
                  (f32)(self->x + self->w) + half, (f32)(self->y + self->h) + off);
    Mtx m;
    func_004A7550(&m);
    func_004A5348(1);
    func_004A53F8();
    func_004A7698(&m);
    func_004A7A00();
    func_004A7550(&m);
    Mtx inv;
    func_00216660(&inv, &m);
    func_004A5400();
    func_004A5348(0);
    func_001056A0(self);
    func_004A1638(6);
    func_004A2808(0x44, 1.0f);
    func_004A1638(5);
    f32 x0 = rect->x;
    f32 y0 = rect->y;
    f32 x1 = x0 + rect->w;
    f32 y1 = y0 + rect->h;
    s32 cur = 0;
    for (f32 t = 0.0f; t < 0.5f; t += 0.075f) {
        func_00216748(&tex[cur ^ 1], &tex[cur]);
        cur ^= 1;
        Tex *src = &tex[cur ^ 1];
        func_004A53F8();
        Vec v;
        v.x = 0.0f;
        v.y = 1.0f;
        v.z = 0.0f;
        v.w = t;
        func_004A74B4(&inv);
        Vec out;
        func_004A7AA8(&out, &v);
        f32 a = out.y;
        f32 ny = -a;
        a = -(out.z + out.w) / a;
        f32 b = -(ny + out.w) / out.z;
        func_004A5400();
        Vec3 pos[4];
        Vec2 uv[4];
        a = (1.0f - a) * 0.5f;
        f32 depth = (b + 1.0f) * 0.5f;
        f32 py = a * (y1 - y0) + y0;
        n = src->h;
        f32 tv = a * (f32)(src->y + n);
        pos[0].x = x0; pos[0].y = py; pos[0].z = 1.0f;
        pos[1].x = x1; pos[1].y = py; pos[1].z = 1.0f;
        pos[2].x = x1; pos[2].y = y1; pos[2].z = depth;
        pos[3].x = x0; pos[3].y = y1; pos[3].z = depth;
        uv[0].u = 0.0f; uv[0].v = tv;
        n = src->w;
        uv[1].u = (f32)(src->x + n); uv[1].v = tv;
        uv[2].u = (f32)(src->x + src->w); uv[2].v = (f32)(src->y + src->h);
        uv[3].u = 0.0f; uv[3].v = (f32)(src->y + src->h);
        func_004A1638(5);
        func_004A1638(6);
        func_004A2808(0x64, 0.7f);
        func_00105728(src);
        func_001056A0(self);
        func_004AA1D8(1.0f, 1.0f, 1.0f, 1.0f);
        func_0049B850(4, pos, uv, 0);
    }
    func_004A29A8(1);
    Tex *q = tex + 2;
    while (tex != q) {
        --q;
        func_00105280(q, 2);
    }
}
