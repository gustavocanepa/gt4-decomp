/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
struct RefCounter;
struct P20 { char pad[0x20]; s32 unk20; };
extern "C" void mMemoryCardFileHandle__destroy(void *, int);
extern "C" void mMemoryCardFile__structor_0(void *, s32);
extern "C" void mMemoryCardManagerHandle__destroy(void *, int) throw();
extern "C" s32 mMemoryCardManager__initHandleFromCast(void *, s32) throw();
extern "C" s32 func_001D27D0(s32, s32);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, s32);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void RefCounter__retain(RefCounter *);
extern "C" void RefCounter__release(RefCounter *);

extern "C" void MMemoryCardManager__getFile(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 b0[4];
    P20 *b1[4];
    s32 b2[4];
    if (arg2 > 0) {
        hInt__initHandleFromCast(b0, arg3);
        P20 **p1 = b1;
        mMemoryCardManager__initHandleFromCast(p1, arg1);
        s32 s0 = (*p1)->unk20;
        s32 v = func_001D27D0(s0, adhoc__readWordAt0x10_002FE250(b0[0]));
        if (v != 0) {
            s32 *p2 = b2;
            mMemoryCardFile__structor_0(p2, v);
            if (arg0 != p2) {
                s32 n = *p2;
                if (n != 0) {
                    RefCounter__retain((RefCounter *)n);
                }
                s32 old = *arg0;
                if (old != 0) {
                    RefCounter__release((RefCounter *)old);
                }
                *arg0 = n;
            }
            mMemoryCardFileHandle__destroy(p2, 2);
        }
        mMemoryCardManagerHandle__destroy(p1, 2);
        HInt__dtor(b0, 2);
    }
}
