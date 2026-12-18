#include "types.h"

struct Handle {
    void *p;
    char pad[0xC];
};

extern "C" void mSelectBoxHandle__destroy(void *arg0, int arg1);
extern "C" void mSelectBox__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_002DB080(void *arg0, void *arg1, char *arg2);
extern "C" void mRenderContextHandle__destroy(void *arg0, int arg1);
extern "C" void mRenderContext__initHandleFromCast(void *arg0, void *arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void hInt__initHandleFromCast(void *arg0, void *arg1);
extern "C" char *adhoc__readWordAt0x10_002FE250(void *arg0);

extern "C" void MSelectBox__moveIndex(void *arg0, void *arg1, s32 n, void **args) {
    if (n >= 2) {
        Handle h0;
        Handle b;
        Handle c;
        Handle *pb;
        Handle *pc;
        mSelectBox__initHandleFromCast(&h0, arg1);
        pb = &b;
        mRenderContext__initHandleFromCast(pb, args);
        pc = &c;
        hInt__initHandleFromCast(pc, args + 1);
        {
            void *bp = pb->p;
            void *hp = h0.p;
            func_002DB080(hp, bp, adhoc__readWordAt0x10_002FE250(pc->p));
        }
        HInt__dtor(pc, 2);
        mRenderContextHandle__destroy(pb, 2);
        mSelectBoxHandle__destroy(&h0, 2);
    }
}
