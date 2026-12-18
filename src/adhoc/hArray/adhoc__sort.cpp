#include "types.h"
struct H { s32 p; s32 pad[3]; };
struct W { char *vp; char sub[4]; int pad[2]; };
extern char D_006734F0[], hArrayCompare__vtable[], FunctionCompare__vtable[];
extern "C" void hArrayHandle__destroy(void *, int) throw();
extern "C" void hArray__initHandleFromCast(void *, s32) throw();
extern "C" void func_002F03C8(s32, W *);
extern "C" void hFunctionObjectHandle__copyRetained(void *, void *);
extern "C" void hFunctionObjectHandle__destroy(void *, int);
extern "C" void hFunctionObject__initHandleFromCast(void *, void *);

static inline void finish(H *it, W *o, char *v) { o->vp=v; hArrayHandle__destroy(it,2); }
extern "C" void adhoc__sort(void *self, s32 unused, s32 sel, void *arg3) {
    H it;
    if (sel == 0) {
        W o;
        hArray__initHandleFromCast(&it, unused);
        char *bv = hArrayCompare__vtable;
        W *po = &o;
        s32 itp = it.p;
        po->vp = D_006734F0;
        func_002F03C8(itp, po);
        finish(&it, po, bv);
    } else if (sel == 1) {
        H s20;
        W s30;
        hArray__initHandleFromCast(&it, unused);
        char *bv = hArrayCompare__vtable;
        H *p20 = &s20;
        hFunctionObject__initHandleFromCast(p20, arg3);
        W *p30 = &s30;
        s32 itp = it.p;
        char *p34 = p30->sub;
        char *v2 = FunctionCompare__vtable;
        p30->vp = v2;
        hFunctionObjectHandle__copyRetained(p34, p20);
        func_002F03C8(itp, p30);
        p30->vp = v2;
        hFunctionObjectHandle__destroy(p34, 2);
        p30->vp = bv;
        hFunctionObjectHandle__destroy(p20, 2);
        hArrayHandle__destroy(&it, 2);
    }
}
