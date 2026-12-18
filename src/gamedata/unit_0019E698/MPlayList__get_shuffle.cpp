#include "types.h"

struct MPlayList_obj {
    char pad0[6];
    u8 shuffle;
};

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}

extern "C" void mPlayListHandle__destroy(void *arg0, s32 arg1);
extern "C" void * mPlayList__initHandleFromCast(void *arg0, void *arg1);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void * adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

extern "C" void MPlayList__get_shuffle(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        v_s0 = vcall_58((char *)(*(s32 *)(char *)arg3));
        mPlayList__initHandleFromCast(buf0, arg1);
        ((MPlayList_obj *)((s32 *)buf0[0])[4])->shuffle = v_s0 != 0;
        mPlayListHandle__destroy(buf0, 2);
    } else {
        p_s2 = buf1;
        mPlayList__initHandleFromCast(p_s2, arg1);
        adhoc__boxInt(buf0, ((MPlayList_obj *)((s32 *)p_s2[0])[4])->shuffle != 0);
        if (arg0 != buf0) {
            newVal = buf0[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(buf0, 0x2);
        mPlayListHandle__destroy(p_s2, 0x2);
    }
}
