/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
struct VE { s16 delta; s16 index; s32 (*fn)(void *); };
struct VO { char pad[4]; VE *vtbl; };
static inline s32 vcall(char *o) {
    VE *e = (VE *)((char *)((VO *)o)->vtbl + 0x58);
    return e->fn(o + e->delta);
}
extern "C" void *mFlashFace__initHandleFromCast(void *) throw();
extern "C" void mFlashFaceHandle__destroy(void *, s32) throw();
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
struct Obj { char pad[0xB4]; unsigned low:7; unsigned disk:1; unsigned high:24; };
extern "C" void MFlashFace__get_pause(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 v_s0;
    s32 t1;
    s32 *p_s1;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        mFlashFace__initHandleFromCast(buf0);
        v_s0 = buf0[0];
        t1 = vcall((char *)*(s32 *)arg3);
        ((Obj *)v_s0)->disk = t1 != 0;
        mFlashFaceHandle__destroy(buf0, 2);
    } else {
        p_s1 = buf1;
        mFlashFace__initHandleFromCast(p_s1);
        adhoc__boxInt(buf0, ((Obj *)*p_s1)->disk);
        if (arg0 != buf0) {
            newVal = buf0[0];
            if (newVal != 0) RefCounter__retain(newVal);
            oldVal = *arg0;
            if (oldVal != 0) RefCounter__release(oldVal);
            *arg0 = newVal;
        }
        HInt__dtor(buf0, 2);
        mFlashFaceHandle__destroy(p_s1, 2);
    }
}
