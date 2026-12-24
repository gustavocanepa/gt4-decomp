/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 2 of 471 instructions differ. Before the func_004A6788 call in the pass loop the
 * D359 (prototype sweep): func_004A29A8 takes unsigned char, as its matched definition declares; equal count.
 * original issues `mtc1 $zero, $f12` (the reload of the zero argument) before the loop counter's
 * `addiu $s4, $s4, 1`; this draft issues them the other way round. Moving i++, the zero variable or
 * the argument temporaries in the source does not change the order. Not part of the build.
 *
 * mRenderContextPS2 virtual 64: renders the view through the frame buffer records of D_0061850C.
 * The owner's virtual 0x1F8 maps the view's rectangle; the view's mode gives 2 or 4 sub-passes.
 * Unless the context is hidden it sets up the render state, two frame contexts and a texture
 * holder, sets the projection from the camera (fov / 2 in radians through func_0057D380), then
 * runs one pass (two when the view is stereo), each drawing the view (and the second view when it
 * is translucent or stereo) through func_00216E78 and copying the result rectangle back with
 * func_004A6788. Retail details: the source rectangle's address is held from the start
 * (`Rect *pi = &in`), the output rectangle is cleared with one chained float store, 0.3 and 0.5
 * are float locals, one `zero` local is shared by the zero arguments, and the result context is
 * chosen through `which = 1` declared before the loop. */
struct VEntry { short delta; short index; void *fn; };
struct Rect { float x, y, w, h; };
struct Frame { char pad0[8]; int width; char pad0C[0x30]; };
struct Ctx { int f0; int f4; int f8; int fC; int x; int y; int w; int h; char pad20[0x20]; };
struct Holder { int f0; int f4; int f8; char padC[0x34]; };
struct Cam { char pad0[8]; float near; float far; };
struct Info { char pad0[0x18]; int id; };
struct Self { int f0; char *vtbl; char pad8[0x1DA0 - 8]; int hidden; };
struct View { char pad0[0x48]; char *vtbl; };
struct Src { int f0; char *vtbl; };

extern "C" {
Rect *func_0021A760(View *);
int func_0021A808(View *);
void func_004AA4A0(void);
void func_004A5418(int);
void func_004AB040(int);
void func_004A1638(int);
void func_004A26F0(int);
void func_004A4550(int, int);
void func_004A2930(int, int, int, int);
void func_00105378(Ctx *, Frame *);
void func_00105528(Ctx *);
void func_00105670(Ctx *);
void func_001056A0(void *);
void func_00105708(void *);
void func_00107AE8(Holder *);
Src *func_0021A7C8(View *);
void func_00107BE8(Holder *, Info *);
void func_0049CE68(int);
void func_001FE5B0(void *, Holder *);
void func_004A60B0(float, float, float, float);
void func_0049F7D8(float, float, float, float, float, float);
Cam *func_0021A798(View *);
void func_004A5348(int);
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
void func_00216E78(Rect *, View *, Ctx *, void *, Ctx *, int, int, View *, int);
void func_004A5400(void);
void func_00105728(Ctx *);
void func_001054A0(Ctx *, int);
void func_004A29A8(unsigned char);
float func_002317C8(Self *);
void func_004AA1D8(float, float, float, float);
void func_004A2808(signed char, float);
void func_004A6788(float, float, float, float, float, float, float, float);
void func_00105280(void *, int);
void func_001055C0(Ctx *);
void func_004A5688(void);
void func_00107B00(Holder *, int);
}
struct FrameTable { Frame f[2]; int cur; char pad7C[0xF8 - 0x7C]; char back[4]; };
extern FrameTable D_0061850C;
extern char D_006184D0[];
extern char D_00618604[];
extern char D_00618E40[];

extern "C" void func_00217058(Self *self, View *view, View *other)
{
    Rect in;
    Rect out;
    Rect *pi = &in;
    Rect *r = func_0021A760(view);
    pi->x = r->x;
    pi->y = r->y;
    pi->w = r->w;
    pi->h = r->h;
    out.x = out.w = out.y = out.h = 0.0f;
    {
        VEntry *e = (VEntry *)(self->vtbl + 0x1F8);
        ((void (*)(void *, Rect *, Rect *))e->fn)((char *)self + e->delta, &out, pi);
    }
    int count = func_0021A808(view);
    if (count == 0 || count == 2) count = 2;
    else count = 4;
    func_004AA4A0();
    float dim = 0.3f;
    if (self->hidden != 0) return;

    func_004A5418(0x887);
    func_004AB040(8);
    func_004A1638(5);
    func_004A26F0(3);
    func_004A1638(0x64);
    func_004AB040(8);
    func_004A4550(1, 0);
    func_004A2930(1, 1, 1, 1);
    FrameTable *ft = &D_0061850C;
    Frame *frame = &ft->f[ft->cur];
    Ctx a;
    func_00105378(&a, frame);
    Ctx b;
    func_00105378(&b, frame);
    a.f4 = 0;
    func_00105528(&a);
    func_00105670(&a);
    b.f4 = 0;
    func_00105528(&b);
    func_001056A0(&b);
    func_00105708(ft->back);
    Holder h;
    func_00107AE8(&h);
    Src *src = func_0021A7C8(view);
    if (src != 0) {
        VEntry *e = (VEntry *)(src->vtbl + 0x80);
        Info *info = ((Info *(*)(void *))e->fn)((char *)src + e->delta);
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
    Cam *cam = func_0021A798(view);
    func_004A5348(1);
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
    func_004A5348(0);
    func_004A53F8();
    func_004A2980(0xFFFFFF);
    func_004A3078(0x80000000);
    func_004A3230(1);
    func_004A2980(-1);
    func_004A7454();
    {
        VEntry *e = (VEntry *)(view->vtbl + 0x18);
        ((void (*)(void *))e->fn)((char *)view + e->delta);
    }
    int stereo = func_0021A7F8(view);
    if (other != 0 && (stereo != 0 || func_0021A7E8(other) < 0.99f)) both = 1;
    float alpha = func_0021A7E8(view);
    int which = 1;
    for (int i = 0; i < (stereo ? 2 : 1); i++) {
        int flag = stereo ? i == 0 : 0;
        func_004A53F8();
        {
            VEntry *e = (VEntry *)(view->vtbl + 0x10);
            ((void (*)(void *, int))e->fn)((char *)view + e->delta, flag);
        }
        {
            VEntry *e = (VEntry *)(view->vtbl + 0x20);
            ((void (*)(void *))e->fn)((char *)view + e->delta);
        }
        func_00216E78(&out, view, &b, frame, &a, flag ? count / 2 : count, flag, both ? 0 : other, 0);
        if (both) func_00216E78(&out, other, &b, &a, &a, 1, flag, 0, 1);
        func_004A5400();
        Ctx *res = which ? &a : &b;
        func_00105728(res);
        Ctx tmp;
        func_00105378(&tmp, frame);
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
        else func_004A2808(0x64, alpha);
        float tw = tmp.f8;
        float th = func_00105818(&tmp);
        func_004A6788(zero, zero, tw, th, res->x, res->y, res->x + res->w, res->y + res->h);
        func_00105280(&tmp, 2);
    }
    func_0049CE68(0);
    func_004A5348(0);
    func_004A5400();
    func_004A5348(1);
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
    func_00107B00(&h, 2);
    func_00105280(&b, 2);
    func_00105280(&a, 2);
}
