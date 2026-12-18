/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef short s16;
typedef int s32;
typedef long long s64;

struct RefCounter;
struct VEntry {
    s16 delta;
    s16 pad;
    s32 (*fn)(void *);
};
struct VObj {
    char pad0[4];
    VEntry *vtbl;
};
struct Arg3 {
    VObj *a;
    VObj *b;
};
struct Local {
    char pad0[0x18];
};
extern "C" void mCarGarageHandle__destroy(void *, int) throw();
extern "C" void mCarGarage__initHandleFromCast(void *, s32) throw();
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);
extern "C" s64 func_0044A048(void *o, s64 key, s32 arg2);

static inline s32 vcall_58(VObj *o) {
    VEntry *e = &o->vtbl[11];
    return e->fn((char *)o + e->delta);
}

extern "C" void MCarGarage__isExistParts(s32 *arg0, s32 arg1, s32 arg2, Arg3 *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    if (arg2 >= 2) {
        s32 s0;
        mCarGarage__initHandleFromCast(buf0, arg1);
        s0 = vcall_58(arg3->a);
        s32 r2 = vcall_58(arg3->b);
        s32 res = ~func_0044A048((char *)buf0[0] + 0x18, s0, r2) != 0;
        s32 *p = buf1;
        adhoc__boxInt(p, res);
        if (arg0 != p) {
            s32 v = *p;
            if (v != 0) {
                RefCounter__retain((RefCounter *)v);
            }
            s32 old = *arg0;
            if (old != 0) {
                RefCounter__release((RefCounter *)old);
            }
            *arg0 = v;
        }
        HInt__dtor(p, 2);
        mCarGarageHandle__destroy(buf0, 2);
    }
}
