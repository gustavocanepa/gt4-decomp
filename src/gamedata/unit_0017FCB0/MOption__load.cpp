#include "types.h"

struct H {
    void *p;
    char pad[12];
};

struct Str {
    char *p;
    char pad[0xC];
};

extern "C" void mOptionHandle__destroy(void *, int) throw();
extern "C" void mOption__initHandleFromCast(void *, void *) throw();
extern "C" s32 func_0018FF68(void *, s32, const char *);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" int adhoc__readWordAt0x10_002FE250(void *);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" Str *adhoc__add0x10ToInput_00314920(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);

extern "C" void MOption__load(H *dst, void *a1, s32 n, char *args) {
    if (n >= 2) {
        H o0, h1, h2, h3;
        mOption__initHandleFromCast(&o0, a1);
        H *p1 = &h1;
        hInt__initHandleFromCast(p1, args);
        H *p2 = &h2;
        hString__initHandleFromCast(p2, args + 4);
        void *o = o0.p;
        s32 v = adhoc__readWordAt0x10_002FE250(p1->p);
        Str *t = adhoc__add0x10ToInput_00314920(p2->p);
        const char *c;
        s32 len = *(s32 *)(t->p - 0x10);
        if (len == 0) {
            c = "";
        } else {
            t->p[len] = 0;
            c = t->p;
        }
        adhoc__boxInt(&h3, func_0018FF68(o, v, c));
        H *p3 = &h3;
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
        HInt__dtor(p1, 2);
        mOptionHandle__destroy(&o0, 2);
    }
}
