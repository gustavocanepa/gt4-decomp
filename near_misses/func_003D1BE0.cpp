/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 271 of 603 instructions differ (91 aligned diff-lines). Not part of the build. */
typedef int s32;
typedef float f32;

struct Elem { f32 x, y, z; };
struct Frame {
    Elem rows[4][4];
    f32 c0[4];
    f32 d0[4];
    s32 e0[4];
};
struct Mat { f32 m[4][4]; };
struct Vec { f32 x, y, z, w; };
struct Motion { char pad[0x10]; };
struct Info { char pad[0x2E]; unsigned short count; char pad30[0x7C - 0x30]; s32 *out;
    s32 getCount() const { return count; }
};
struct Part { s32 anim; char body[0xA9C]; s32 flag; };
struct Pair { s32 busy[2]; char pad8[8]; f32 f10; char pad14[0x10]; char view[0xC]; f32 f30; char pad34[0x6C]; };
struct Wheel { f32 f0; f32 x, y, z; f32 angle; char pad14[0x1C - 0x14]; char sub[0x170 - 0x1C]; s32 a, b; };

struct CamRow { char pad[0x90F0]; f32 x, y, z; };
struct Speed { f32 v; s32 pad; };
struct Track {
    char pad0[0x90F0];
    Elem cam[4];
    char pad9120[0x96D0 - 0x9120];
    Speed sideSpeed[4][4];
    char pad9750[0x9790 - 0x9750];
    Speed fwdSpeed[4][4];
};
struct Scene {
    char pad0[0x3E4];
    Wheel wheels[5][6];
    char pad2FF4[0x38C4 - 0x2FF4];
    Part parts[6];
    Pair pairs[4];
    char pad7B1C[0x8F30 - 0x7B1C];
    f32 heading[4];
    char pad8F40[0x9140 - 0x8F40];
    f32 blend[4][4];
    char pad91A0[0x9674 - 0x91A0];
};

extern s32 D_00845680[];

extern "C" {
Info *func_003CC8E8(void *) throw();
void *func_003CC840(void *, s32);
void func_003CC498(void *, void *, void *, s32);
void *func_0034C190(void *, s32);
s32 func_003CF5C8(void *, s32, void *, s32, s32);
void func_004A5348(s32);
void func_004A53F8(void);
void func_004A5400(void);
void func_004A7454(void);
void func_004A7844(f32, f32, f32);
void func_004A79B0(f32);
void func_004A7890(f32, f32, f32);
void func_004A7550(Mat *);
void func_004A7698(Mat *);
f32 func_003CA038(s32);
s32 func_003D0B70(f32, f32, f32);
void func_003C9F00(char *, s32);
void func_00427820(Motion *);
void *func_003CC808(void *);
void func_00427830(Motion *, Info *, void *);
s32 func_003CC958(s32);
void func_003C9F18();
void func_00428D48(Motion *, s32, s32, s32, char *, s32, f32, f32);
void func_0040A1D0(void *, s32);
void *func_003C9FC8(s32);
void func_00455610(Info *, void *, s32);
void func_003CA0C8(s32, f32 *, f32 *, f32 *);
void func_003CA668(Frame *, s32, s32, f32, f32, f32);
void func_00398758(s32, Vec *);
int func_0048D280(Vec *, Mat *, Vec *);
void func_0049AB58(f32);
void func_004A29A8(s32);
void *func_003CC920(void *);
void func_003D0BD0(void *, s32, s32, char *);
f32 func_00455000(char *, f32);
void func_004567E0(s32);
Mat *func_003C9F18p(s32) __asm__("func_003C9F18");
void func_003CA698(Frame *, char *, f32, f32);
void func_003CAAC8(Frame *);
void func_003D26C0(void *, void *);
}

static inline f32 sqrt_s(f32 x) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }
static inline void barrier() { __asm__ volatile("" ::: "memory"); }
static inline s32 stateOf(char *b, s32 view) { return *(s32 *)(b + view * 4 + 0x30); }
static inline s32 kindOf(char *b, s32 i) { return *(s32 *)(b + i * 4 + 0xF0); }
static inline void clampXZ(f32 &x, f32 &z, f32 len)
{
    f32 d = x * x + z * z;
    if (d >= 2.25f) {
        d = 1.0f / sqrt_s(d);
        x = x * d * len;
        z = z * d * len;
    }
}
static inline void transposeRot(Mat *dst, Mat *src)
{
    dst->m[0][0] = src->m[0][0];
    dst->m[0][1] = src->m[1][0];
    dst->m[0][2] = src->m[2][0];
    dst->m[1][0] = src->m[0][1];
    dst->m[1][1] = src->m[1][1];
    dst->m[1][2] = src->m[2][1];
    dst->m[2][0] = src->m[0][2];
    dst->m[2][1] = src->m[1][2];
    dst->m[2][2] = src->m[2][2];
    dst->m[3][0] = dst->m[3][1] = dst->m[3][2] = 0.0f;
    dst->m[0][3] = dst->m[1][3] = dst->m[2][3] = 0.0f;
    dst->m[3][3] = 1.0f;
}
static inline void clearFrame(Frame *f)
{
    for (s32 k = 0; k < 4; k++) {
        f->e0[k] = 0;
        f->d0[0] = f->c0[0] = 0.0f;
    }
}
static inline f32 deg(f32 a) { return a * 180.0f / 3.1415f; }

extern "C" void func_003D1BE0(Scene *scene, s32 view, void *race, s32 arg)
{
    char *self = (char *)scene;
    Frame frame;
    Mat world;
    Motion motion;
    f32 px, py, pz;
    Mat local;
    Vec dir;
    Vec rel;
    Mat flat;
    s32 changed;
    void *car;
    s32 sel;

    if (!func_003CC8E8(self) || !(func_003CC8E8(self)->getCount() < 21))
        return;
    s32 last = *(s32 *)(self + 0x9674);
    __asm__ volatile("" ::: "memory");
    s32 v = view;
    *(s32 *)(self + 0x9674) = v;
    changed = v != last;
    char *sub = self + 4;
    s32 view4 = v * 4;
    func_003CC498(sub, func_003CC840(self, view4), race, view);
    *(s32 *)(self + 0x9678) = v;
    car = func_0034C190(race, view);
    sel = *(s32 *)(sub + view4 + 0x9680);
    clearFrame(&frame);
    f32 cpi = 3.1415f;
    f32 c180 = 180.0f;
    f32 c15 = 1.5f;
    for (s32 i = 0; i < 6; i++) {
        s32 ok = func_003CF5C8(self, i, car, sel, view);
        s32 kind = kindOf(self + 0xC, i);
        Wheel *w = &scene->wheels[view][i];
        char *basep = (char *)self + i * 0xAA4;
        Part *part = (Part *)(basep + 0x38C4);
        Pair *pair = &scene->pairs[view];
        if (ok < 0 || kind == 2)
            continue;
        s32 busy = 0;
        if (w->a || w->b)
            busy = 1;
        if (busy)
            continue;
        func_004A5348(0);
        func_004A53F8();
        func_004A7454();
        Track *track = (Track *)(self + 8);
        CamRow *cam = (CamRow *)((char *)track + view * 12);
        f32 cz = cam->z;
        f32 cx = cam->x;
        barrier();
        f32 cy = cam->y;
        func_004A7844(cx, cy, cz);
        func_004A79B0(*(f32 *)((char *)self + 0x8F30 + view4) * c180 / cpi);
        func_004A7844(w->x, w->y, w->z);
        func_004A79B0((w->angle + func_003CA038(kind)) * c180 / cpi);
        func_004A7890(0.94f, 0.94f, 0.94f);
        func_004A7550(&world);
        func_004A5400();
        if (!func_003D0B70(world.m[3][0], world.m[3][1], world.m[3][2]))
            continue;
        func_003C9F00(scene->parts[i].body, i);
        s32 near = kind < 3;
        char *slot = (char *)self + 0x38C8 + i * 0xAA4;
        if (!near) {
            part = (Part *)(basep + 0x38C4);
            part->flag = 1;
        } else if (part->flag || changed) {
            part->flag = 0;
            func_004A53F8();
            func_004A7454();
            func_00427820(&motion);
            Info *info = func_003CC8E8(self);
            func_00427830(&motion, info, func_003CC808(self));
            f32 t;
            if (func_003CC958(i))
                t = scene->blend[view][i];
            else
                t = 0.0f;
            s32 anim;
            if (func_003CC958(i) && pair->busy[i & 1]) {
                if (i < 2)
                    anim = *(s32 *)(slot + 0x1544);
                else
                    anim = *(s32 *)((char *)self + 0x237C + i * 0xAA4);
            } else
                anim = part->anim;
            s32 a540 = *(s32 *)(slot + 0x540);
            f32 wf0 = w->f0;
            func_00428D48(&motion, anim, (s32)func_003C9F18, a540, slot + 0xA8C, 0, wf0, t);
            func_004A5400();
        }
        func_0040A1D0(w->sub, arg);
        if (!near) {
            void *model = func_003C9FC8(kind);
            if (model) {
                func_004A53F8();
                func_004A7698(&world);
                func_00455610(func_003CC8E8(self), model, 0);
                func_004A5400();
                if (func_003CC958(i)) {
                    func_003CA0C8(kind, &px, &py, &pz);
                    func_004A53F8();
                    func_004A7454();
                    func_004A7698(&world);
                    func_004A7844(px, py, pz);
                    func_004A7550(&local);
                    frame.e0[i] = 1;
                    barrier();
                    f32 lx = local.m[3][0];
                    f32 lz = local.m[3][2];
                    f32 ly = local.m[3][1];
                    func_003CA668(&frame, i, 3, lx, ly, lz);
                    func_004A5400();
                }
            }
        } else {
            func_004A53F8();
            Mat *lp = &local;
            f32 t00 = world.m[0][0];
            f32 t01 = world.m[0][1];
            f32 t02 = world.m[0][2];
            f32 t10 = world.m[1][0];
            f32 t11 = world.m[1][1];
            f32 t12 = world.m[1][2];
            f32 t20 = world.m[2][0];
            f32 t21 = world.m[2][1];
            f32 t22 = world.m[2][2];
            lp->m[0][0] = t00;
            lp->m[0][1] = t10;
            lp->m[1][1] = t11;
            lp->m[2][1] = t12;
            lp->m[0][2] = t20;
            lp->m[3][0] = lp->m[3][1] = lp->m[3][2] = 0.0f;
            lp->m[1][2] = t21;
            lp->m[1][0] = t01;
            lp->m[2][0] = t02;
            lp->m[2][2] = t22;
            lp->m[0][3] = lp->m[1][3] = lp->m[2][3] = 0.0f;
            flat.m[0][0] = 1.0f;
            lp->m[3][3] = 1.0f;
            func_00398758(arg, &dir);
            dir.w = 0.0f;
            func_0048D280(&rel, lp, &dir);
            clampXZ(rel.x, rel.z, c15);
            char *pos = slot + 0xA8C;
            flat.m[1][0] = rel.x; flat.m[2][0] = 0.0f; flat.m[3][0] = 0.0f;
            flat.m[0][1] = 0.0f; flat.m[1][1] = 0.0f; flat.m[2][1] = 0.0f; flat.m[3][1] = 0.0f;
            flat.m[0][2] = 0.0f; flat.m[2][2] = 1.0f; flat.m[3][2] = 0.0f;
            flat.m[0][3] = 0.0f; flat.m[1][3] = 0.0f; flat.m[2][3] = 0.0f; flat.m[3][3] = 1.0f;
            flat.m[1][2] = rel.z;
            func_004A7698(&world);
            func_004A53F8();
            func_004A5348(1);
            func_004A53F8();
            func_0049AB58(0.01f);
            func_004A5348(0);
            func_004A7698(&flat);
            func_004A29A8(0);
            func_003D0BD0(func_003CC920(self), 0, *(s32 *)(slot + 0x540), pos);
            func_004A29A8(1);
            func_004A5348(1);
            func_004A5400();
            func_004A5348(0);
            func_004A5400();
            if (!(kind >= 0)) {
                f32 q = func_00455000(pos, 1.1f) / 420.0f;
                D_00845680[1] = q < 0.5f;
            } else {
                D_00845680[1] = kind;
            }
            func_003CC8E8(self)->out[5] = (s32)D_00845680;
            func_004567E0(0);
            func_003D0BD0(func_003CC8E8(self), *(s32 *)(slot + 0xA98), *(s32 *)(slot + 0x540), pos);
            func_004567E0(1);
            func_004A5400();
            if (func_003CC958(i)) {
                Mat *m = func_003C9F18p(*(s32 *)(slot + 0xA98));
                if (m) {
                    func_004A53F8();
                    func_004A7454();
                    f32 lz = local.m[3][2];
                    func_004A7698(&world);
                    func_004A7698(m);
                    func_004A7550(&local);
                    frame.e0[i] = 1;
                    barrier();
                    f32 ly = local.m[3][1];
                    f32 lx = local.m[3][0];
                    func_003CA668(&frame, i, 3, lx, ly, lz);
                    func_004A5400();
                }
            }
        }
        if (func_003CC958(i)) {
            frame.c0[i] = track->sideSpeed[view][i].v * 6.24f;
            frame.d0[i] = track->fwdSpeed[view][i].v * 6.24f;
        }
    }
    func_003CA698(&frame, (char *)self + 0x78C0 + (view4 + view) * 32, *(f32 *)((char *)self + 0x78CC + (view4 + view) * 32), *(f32 *)((char *)self + 0x78AC + (view4 + view) * 32));
    func_003CAAC8(&frame);
    if (stateOf(self + 0xC, view) == 0)
        func_003D26C0(self, car);
}
