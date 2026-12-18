#include "types.h"

struct H {
    void *p;
    char pad[12];
};

extern "C" void mOptionHandle__destroy(void *, int) throw();
extern "C" void mOption__initHandleFromCast(void *, void *) throw();
extern "C" s32 func_0018FD50(void *, void *, void *, s32);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" int adhoc__readWordAt0x10_002FE250(void *);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" int hString__initHandleFromCast(void *, void *);
extern "C" char *func_00314AD8(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);

extern "C" void MOption__getDeviceFeedback(H *dst, void *a1, s32 n, char *args) {
    if (n >= 2) {
        H o0, h1, h2, h3;
        s32 v = 0;
        mOption__initHandleFromCast(&o0, a1);
        H *p1 = &h1;
        hString__initHandleFromCast(p1, args);
        H *p2 = &h2;
        hString__initHandleFromCast(p2, args + 4);
        H *p3;
        if (n >= 3) {
            p3 = &h3;
            hInt__initHandleFromCast(p3, args + 8);
            v = adhoc__readWordAt0x10_002FE250(p3->p);
            HInt__dtor(p3, 2);
        } else {
            p3 = &h3;
        }
        void *o = o0.p;
        char *c1 = func_00314AD8(p1->p);
        char *c2 = func_00314AD8(p2->p);
        adhoc__boxInt(p3, func_0018FD50(o, c1, c2, v));
        if (dst != p3) {
            void *s0 = p3->p;
            if (s0 != 0) {
                RefCounter__retain(s0);
            }
            if (dst->p != 0) {
                RefCounter__release(dst->p);
            }
            dst->p = s0;
        }
        HInt__dtor(p3, 2);
        hStringHandle__destroy(p2, 2);
        hStringHandle__destroy(p1, 2);
        mOptionHandle__destroy(&o0, 2);
    }
}
