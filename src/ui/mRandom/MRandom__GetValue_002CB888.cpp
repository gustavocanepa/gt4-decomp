/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef float f32;

struct RefCounter;

struct VEntry {
    short delta;
    short index;
    s32 (*fn)(char *);
};

struct Vobj {
    char pad0[4];
    char *vt;
};

struct Handle {
    void *p;
    char pad[0xC];
};

struct Arr {
    char pad0[8];
    Vobj *obj;
};

extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void hInt__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 adhoc__readWordAt0x10_002FE250(void *arg0);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);
extern "C" void libstream__writeWordAt0x0(void *arg0, s32 arg1);
extern "C" f32 mBlockTransition__getBlock(void *arg0, f32 a, f32 b);
extern "C" f32 func_00579398(f32 a);

static inline void assign(Handle *dst, Handle *src) {
    if ((void *)dst != (void *)src) {
        RefCounter *n = (RefCounter *)src->p;
        if (n != 0) {
            RefCounter__retain(n);
        }
        if (dst->p != 0) {
            RefCounter__release((RefCounter *)dst->p);
        }
        dst->p = n;
    }
}

extern "C" void MRandom__GetValue(Handle *arg0, s32 arg1, Arr *arg2) {
    Handle hh[2];
    s32 s1, s3;
    if (arg1 >= 2) {
        hInt__initHandleFromCast(hh, arg2);
        s1 = adhoc__readWordAt0x10_002FE250(hh[0].p);
        HInt__dtor(hh, 2);
        hInt__initHandleFromCast(hh, (char *)arg2 + 4);
        s3 = adhoc__readWordAt0x10_002FE250(hh[0].p);
        HInt__dtor(hh, 2);
        if (arg1 < 3) {
            adhoc__boxInt(hh, (s32)(func_00579398((f32)(s3 - s1)) + (f32)s1));
            assign(arg0, hh);
            HInt__dtor(hh, 2);
        } else {
            Vobj *o = arg2->obj;
            VEntry *e = (VEntry *)(o->vt + 0x58);
            int v = 1;
            libstream__writeWordAt0x0((hh + v), e->fn((char *)o + e->delta));
            adhoc__boxInt(hh, (s32)mBlockTransition__getBlock((hh + 1), (f32)s1, (f32)s3));
            assign(arg0, hh);
            HInt__dtor(hh, 2);
        }
    }
}
