/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;

struct Obj;
struct VEnt { s16 delta; s16 pad; void (*fn)(void *, s32, s32); };
struct VT { char pad[0x338]; VEnt e; };
struct Obj { char pad[4]; VT *vt; };
struct H { Obj *o; char pad[0xC]; };
struct W { s32 v; char pad[0xC]; };

extern "C" void mCompositeHandle__destroy(void *, int) throw();
extern "C" void mComposite__initHandleFromCast(void *, void *) throw();
extern "C" void mRenderContextHandle__destroy(void *, int);
extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" void mWidgetHandle__destroy(void *, int);
extern "C" void mWidget__initHandleFromCast(void *, void *);

static inline void call(Obj *o, s32 a, s32 b) {
    VEnt *e = &o->vt->e;
    e->fn((char *)o + e->delta, a, b);
}

extern "C" void MComposite__removeChild(void *arg0, void *arg1, s32 arg2, char *arg3) {
    H h;
    mComposite__initHandleFromCast(&h, arg1);
    if (arg2 >= 2) {
        W a;
        W b;
        W *pa = &a;
        mRenderContext__initHandleFromCast(pa, arg3);
        W *pb = &b;
        mWidget__initHandleFromCast(pb, arg3 + 4);
        call(h.o, pa->v, pb->v);
        mWidgetHandle__destroy(pb, 2);
        mRenderContextHandle__destroy(pa, 2);
    } else if (arg2 > 0) {
        W a;
        W *pa = &a;
        mWidget__initHandleFromCast(pa, arg3);
        call(h.o, 0, pa->v);
        mWidgetHandle__destroy(pa, 2);
    }
    mCompositeHandle__destroy(&h, 2);
}
