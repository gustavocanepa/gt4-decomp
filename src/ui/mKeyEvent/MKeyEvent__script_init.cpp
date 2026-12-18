/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;

struct Dst { char pad[0x20]; s32 f20; s32 f24; float f28; float f2C; };
struct Holder { Dst *p; char pad[12]; };
struct VEntryI { s16 delta; s16 index; s32 (*fn)(void *); };
struct VEntryF { s16 delta; s16 index; float (*fn)(void *); };
struct VObjI { char pad0[4]; VEntryI *vtbl; };
struct VObjF { char pad0[4]; VEntryF *vtbl; };
struct Args { void *a0; void *a4; VObjI *o8; VObjI *oC; VObjF *o10; VObjF *o14; };

extern "C" void mRenderContextHandle__destroy(void *, int);
extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" void mWidgetHandle__destroy(void *, int);
extern "C" void mWidget__initHandleFromCast(void *, void *);
extern "C" void ui__writeWordAt0x18_0028EA10(void *, s32);
extern "C" void func_0028EA70(void *, s32);
extern "C" void mKeyEventHandle__destroy(void *, int) throw();
extern "C" void mKeyEvent__initHandleFromCast(void *) throw();

static inline s32 vc58(VObjI *o) {
    VEntryI *e = &o->vtbl[11];
    return e->fn((char *)o + e->delta);
}
static inline float vc60(VObjF *o) {
    VEntryF *e = &o->vtbl[12];
    return e->fn((char *)o + e->delta);
}

extern "C" void MKeyEvent__script_init(void *arg0, void *arg1, s32 arg2, Args *arg3) {
    if (arg2 == 6) {
        Holder sp0;
        Holder a;
        Holder b;
        mKeyEvent__initHandleFromCast(&sp0);
        Holder *pa = &a;
        mRenderContext__initHandleFromCast(pa, arg3);
        Holder *pb = &b;
        mWidget__initHandleFromCast(pb, &arg3->a4);
        ui__writeWordAt0x18_0028EA10(sp0.p, *(s32 *)pa);
        func_0028EA70(sp0.p, *(s32 *)pb);
        sp0.p->f20 = vc58(arg3->o8);
        sp0.p->f24 = vc58(arg3->oC);
        sp0.p->f28 = vc60(arg3->o10);
        sp0.p->f2C = vc60(arg3->o14);
        mWidgetHandle__destroy(pb, 2);
        mRenderContextHandle__destroy(pa, 2);
        mKeyEventHandle__destroy(&sp0, 2);
    }
}
