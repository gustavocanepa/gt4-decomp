#include "types.h"

struct Handle {
    void *p;
    char pad[0xC];
};

extern "C" void mMovieFaceHandle__destroy(void *arg0, int arg1);
extern "C" void mMovieFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_0021FC78(void *arg0, void *arg1, char *arg2);
extern "C" void mRenderContextHandle__destroy(void *arg0, int arg1);
extern "C" void mRenderContext__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" char *func_00314AD8(void *arg0);

extern "C" void MMovieFace__load(void *arg0, void *arg1, s32 n, void **args) {
    if (n >= 2) {
        Handle h0;
        Handle b;
        Handle c;
        Handle *pb;
        Handle *pc;
        mMovieFace__initHandleFromCast(&h0, arg1);
        pb = &b;
        mRenderContext__initHandleFromCast(pb, args);
        pc = &c;
        hString__initHandleFromCast(pc, args + 1);
        {
            void *bp = pb->p;
            void *hp = h0.p;
            func_0021FC78(hp, bp, func_00314AD8(pc->p));
        }
        hStringHandle__destroy(pc, 2);
        mRenderContextHandle__destroy(pb, 2);
        mMovieFaceHandle__destroy(&h0, 2);
    }
}
