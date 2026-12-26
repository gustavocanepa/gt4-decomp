/* compiler: ee-gcc2.96-no-strict-aliasing */
/* mRenderContextPS2 virtual slot 64: render a view through the frame buffers,
 * using an additional pass for stereo and optionally drawing the second view.
 * The copy constructor/destructor pairs and 0x3C-byte buffer layout are
 * corroborated by func_00105378, func_00105280 and func_00105818.
 * The texture holder uses the 0x40-byte slot also seen in virtual slot 65;
 * only its first five words are understood.
 * Based on the research draft by alainlacroix102.
 */
#include "view_access.h"

template<class Fn> struct VEntry { short delta; short index; Fn fn; };
struct Rect { float x, y, w, h; };
struct Ctx {
    int f0, f4, width, height, x, y, w, h;
    float f20, f24;
    int f28, f2C, f30, f34, f38;
    Ctx(const Ctx &) __asm__("func_00105378");
    ~Ctx() __asm__("func_00105280");
};
struct Holder {
    int f0, f4, f8, fC, f10;
    char tail[0x40 - 0x14];
    Holder() __asm__("func_00107AE8");
    ~Holder() __asm__("func_00107B00");
};
struct Cam { char pad0[8]; float near; float far; };
struct Info { char pad0[0x12]; unsigned short size, mode; short pad16; int id; };
struct Self { int f0; char *vtbl; char pad8[0x1DA0 - 8]; int hidden; };
struct View { Rect rect; char pad10[0x48 - 0x10]; char *vtbl; };
struct Src { int f0; char *vtbl; };

extern "C" {
int func_0021A808(View *);
void func_004AA4A0(void);
void pglPushAttrib(int);
void func_004AB040(int);
void func_004A1638(int);
void func_004A26F0(int);
void func_004A4550(int, int);
void func_004A2930(int, int, int, int);
int func_00105528(Ctx *);
void func_00105670(Ctx *);
void func_001056A0(Ctx *);
void func_00105708(void *);
void func_00107BE8(Holder *, Info *);
void func_0049CE68(int);
void func_001FE5B0(void *, Holder *);
void func_004A60B0(float, float, float, float);
void func_0049F7D8(float, float, float, float, float, float);
void RaceEntryCar__update(int);
void func_004A53F8(void);
void func_004A7454(void);
int func_00105818(void *);
float func_00201FA0(Cam *);
float func_0057D380(float);
void func_004A59B8(float, float, float, float, float, float, float);
void func_00107328(void *);
void func_004A2980(int);
void func_004A3078(int);
void func_004A3230(int);
int func_0021A7F8(View *);
float func_0021A7E8(View *);
void func_00216E78(const void *, void *, void *, void *, void *, int, int, void *, int);
void func_004A5400(void);
void func_00105728(Ctx *);
void func_001054A0(Ctx *, int);
void func_004A29A8(int);
float func_002317C8(Self *);
void func_004AA1D8(float, float, float, float);
void func_004A2808(signed char, float);
void func_004A6788(float, float, float, float, float, float, float, float);
void func_001055C0(Ctx *);
void func_004A5688(void);
}
struct FrameTable { Ctx f[2]; int cur; char pad7C[0xF8 - 0x7C]; Ctx back; };
extern FrameTable D_0061850C;
extern char D_006184D0[];
extern char D_00618604[];
extern char D_00618E40[];

extern "C" void mRenderContextPS2__virtual_64(Self *self, View *view, View *other)
{
    Rect in;
    Rect out;
    Rect *pi = &in;
    Rect *r = static_cast<Rect *>(func_0021A760(view));
    pi->x = r->x;
    pi->y = r->y;
    pi->w = r->w;
    pi->h = r->h;
    out.x = out.w = out.y = out.h = 0.0f;
    {
        VEntry<void (*)(void *, Rect *, Rect *)> *e = (VEntry<void (*)(void *, Rect *, Rect *)> *)(self->vtbl + 0x1F8);
        e->fn((char *)self + e->delta, &out, pi);
    }
    int count = func_0021A808(view);
    if (count == 0 || count == 2) count = 2;
    else count = 4;
    func_004AA4A0();
    float dim = 0.3f;
    if (self->hidden != 0) return;

    pglPushAttrib(0x887);
    func_004AB040(8);
    func_004A1638(5);
    func_004A26F0(3);
    func_004A1638(0x64);
    func_004AB040(8);
    func_004A4550(1, 0);
    func_004A2930(1, 1, 1, 1);
    FrameTable *ft = &D_0061850C;
    Ctx *frame = &ft->f[ft->cur];
    Ctx a(*frame);
    Ctx b(*frame);
    a.f4 = 0;
    func_00105528(&a);
    func_00105670(&a);
    b.f4 = 0;
    func_00105528(&b);
    func_001056A0(&b);
    func_00105708(&ft->back);
    Holder h;
    Src *src = static_cast<Src *>(func_0021A7C8(view));
    if (src != 0) {
        VEntry<Info *(*)(void *)> *e = (VEntry<Info *(*)(void *)> *)(src->vtbl + 0x80);
        Info *info = e->fn((char *)src + e->delta);
        func_00107BE8(&h, info);
        func_0049CE68(info->id);
    } else {
        func_001FE5B0(D_00618E40, &h);
        func_0049CE68(h.f8);
    }
    int both = 0;
    float zero = 0.0f;
    func_004A60B0(zero, zero, zero, zero);
    float half = 0.5f;
    func_0049F7D8(0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    Cam *cam = static_cast<Cam *>(func_0021A798(view));
    RaceEntryCar__update(1);
    func_004A53F8();
    func_004A7454();
    float cx = out.x + out.w * half;
    float hh = out.h * half;
    float cy = out.y + hh;
    float width = frame->width;
    float height = func_00105818(frame);
    float nearz = cam->near;
    float farz = cam->far;
    float fov = func_00201FA0(cam) * half * 3.14159265f / 180.0f;
    float right = width - cx;
    float bottom = cy - height;
    float t = func_0057D380(fov);
    func_004A59B8(-cx, right, bottom, cy, nearz, farz, hh / t);
    func_00107328(D_006184D0);
    RaceEntryCar__update(0);
    func_004A53F8();
    func_004A2980(0xFFFFFF);
    func_004A3078(0x80000000);
    func_004A3230(1);
    func_004A2980(-1);
    func_004A7454();
    {
        VEntry<void (*)(void *)> *e = (VEntry<void (*)(void *)> *)(view->vtbl + 0x18);
        e->fn((char *)view + e->delta);
    }
    int stereo = func_0021A7F8(view);
    if (other != 0 && (stereo != 0 || func_0021A7E8(other) < 0.99f)) both = 1;
    float alpha = func_0021A7E8(view);
    int which = 1;
    for (int i = 0; i < (stereo ? 2 : 1); i++) {
        int flag = stereo ? i == 0 : 0;
        func_004A53F8();
        {
            VEntry<void (*)(void *, int)> *e = (VEntry<void (*)(void *, int)> *)(view->vtbl + 0x10);
            e->fn((char *)view + e->delta, flag);
        }
        {
            VEntry<void (*)(void *)> *e = (VEntry<void (*)(void *)> *)(view->vtbl + 0x20);
            e->fn((char *)view + e->delta);
        }
        func_00216E78(&out, view, &b, frame, &a, flag ? count / 2 : count, flag, both ? 0 : other, 0);
        if (both) func_00216E78(&out, other, &b, &a, &a, 1, flag, 0, 1);
        func_004A5400();
        Ctx *res = which ? &a : &b;
        func_00105728(res);
        Ctx tmp(*frame);
        func_001054A0(&tmp, 0);
        func_001056A0(&tmp);
        func_004A4550(3, 0);
        func_004A4550(2, 0);
        func_004A29A8(0);
        func_004AB040(5);
        func_004AB040(4);
        func_004A1638(6);
        func_004AA1D8(1.0f, 1.0f, 1.0f, func_002317C8(self));
        if (flag != 0) func_004A2808(0x68, alpha * dim);
        if (flag == 0) func_004A2808(0x64, alpha);
        float tw = tmp.width;
        float th = func_00105818(&tmp);
        func_004A6788(zero, zero, tw, th, res->x, res->y, res->x + res->w, res->y + res->h);
    }
    func_0049CE68(0);
    RaceEntryCar__update(0);
    func_004A5400();
    RaceEntryCar__update(1);
    func_004A5400();
    func_001055C0(&a);
    func_001055C0(&b);
    func_001056A0(frame);
    if (self->hidden == 0) func_00105708(D_00618604);
    func_004A1638(6);
    func_004A2808(0x44, 1.0f);
    func_004AB040(5);
    func_004AB040(4);
    func_004AB040(0x64);
    func_004A29A8(0);
    func_004A5688();
    func_004A2930(1, 1, 1, 0);
}
