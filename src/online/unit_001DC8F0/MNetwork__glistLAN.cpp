#include "types.h"
extern "C" void mNetworkHandle__destroy(void *, int) throw();
extern "C" void mNetwork__initHandleFromCast(void *, s32) throw();
extern "C" s32 func_001F66F8(s32, s32, s32);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
struct H { s32 p[4]; H(const H &); };
extern "C" H adhoc__boxInt(s32);
inline void *operator new(unsigned int, void *p) { return p; }
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

static inline void assign(s32 *dst, s32 *src) { s32 newVal, oldVal;
            if (dst != src) {
                newVal = *src;
                if (newVal != 0) {
                    RefCounter__retain(newVal);
                }
                oldVal = *dst;
                if (oldVal != 0) {
                    RefCounter__release(oldVal);
                }
                *dst = newVal;
            }
}
extern "C" void MNetwork__glistLAN(s32 *arg0, s32 arg1, s32 arg2, char *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 *p_s4;
    s32 *p_s3;
    s32 *p_s1;
    s32 s0;
    s32 r;
    s32 newVal;
    s32 oldVal;
    if (arg2 >= 2) {
        mNetwork__initHandleFromCast(buf0, arg1);
        p_s4 = buf1;
        hInt__initHandleFromCast(p_s4, arg3);
        p_s3 = buf2;
        hInt__initHandleFromCast(p_s3, arg3 + 4);
        s0 = adhoc__readWordAt0x10_002FE250(*p_s4);
        r = func_001F66F8(buf0[0], s0, adhoc__readWordAt0x10_002FE250(*p_s3));
        if (r == 0) {
            new (buf3) H(adhoc__boxInt(0));
            assign(arg0, buf3);
            HInt__dtor(buf3, 2);
        } else {
            new (buf3) H(adhoc__boxInt(1));
            assign(arg0, buf3);
            HInt__dtor(buf3, 2);
        }
        HInt__dtor(p_s3, 2);
        HInt__dtor(p_s4, 2);
        mNetworkHandle__destroy(buf0, 2);
    }
}
