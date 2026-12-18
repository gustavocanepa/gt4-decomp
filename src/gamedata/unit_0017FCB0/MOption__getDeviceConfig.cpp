#include "types.h"

struct H {
    void *p;
    char pad[12];
    void *get() const { return p; }
};

extern "C" void mOptionHandle__destroy(void *, int) throw();
extern "C" void mOption__initHandleFromCast(void *, void *) throw();
extern "C" s32 func_0018FCC8(void *, char *, s32);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" int adhoc__readWordAt0x10_002FE250(void *);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" int hString__initHandleFromCast(void *, void *);
extern "C" char *func_00314AD8(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);

extern "C" void MOption__getDeviceConfig(H *dst, void *a1, s32 n, char *args) {
    if (n > 0) {
        H o0, h1, h2;
        s32 v = 0;
        mOption__initHandleFromCast(&o0, a1);
        H *p1 = &h1;
        hString__initHandleFromCast(p1, args);
        if (n >= 2) {
            hInt__initHandleFromCast(&h2, args + 4);
            v = adhoc__readWordAt0x10_002FE250(h2.get());
            HInt__dtor(&h2, 2);
        }
        H *p2 = &h2;
        void *o = o0.p;
        char *c = func_00314AD8(p1->p);
        adhoc__boxInt(p2, func_0018FCC8(o, c, v));
        if (dst != p2) {
            void *s0 = p2->p;
            if (s0 != 0) {
                RefCounter__retain(s0);
            }
            if (dst->p != 0) {
                RefCounter__release(dst->p);
            }
            dst->p = s0;
        }
        HInt__dtor(p2, 2);
        hStringHandle__destroy(p1, 2);
        mOptionHandle__destroy(&o0, 2);
    }
}
