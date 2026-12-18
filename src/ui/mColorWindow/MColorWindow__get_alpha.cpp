/* Layout backed by include/gt4/mColorWindow.h: slot 57 (0x1C8 / 8) */
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef long s64;
typedef float f32;

extern "C" void mColorWindowHandle__destroy(void *, s32);
extern "C" void mColorWindow__initHandleFromCast(void *, void *);
extern "C" void HFloat__dtor(void *, s32);
extern "C" void adhoc__boxFloat(void *, f32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

struct VEntry_1C8 { s16 delta; s16 index; f32 (*fn)(void *, s32); };
struct VObj_1C8 { char pad0[4]; VEntry_1C8 *vtbl; };
static inline f32 vcall_1c8(char *o, s32 a) {
    VEntry_1C8 *e = &((VObj_1C8 *)o)->vtbl[57];
    return e->fn(o + e->delta, a);
}

extern "C" void MColorWindow__get_alpha(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s3;
    s32 channel;
    s32 newVal;
    s32 oldVal;
    f32 fv;
    mColorWindow__initHandleFromCast(buf0, arg1);
    channel = -1;
    if (arg2 > 0) {
        p_s3 = buf1;
        hInt__initHandleFromCast(p_s3, arg3);
        channel = adhoc__readWordAt0x10_002FE250(p_s3[0]);
        HInt__dtor(p_s3, 0x2);
    } else {
        p_s3 = buf1;
    }
    fv = vcall_1c8((char *)buf0[0], channel);
    adhoc__boxFloat(p_s3, fv);
    if (arg0 != p_s3) {
        newVal = *p_s3;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HFloat__dtor(p_s3, 0x2);
    mColorWindowHandle__destroy(buf0, 0x2);
}
