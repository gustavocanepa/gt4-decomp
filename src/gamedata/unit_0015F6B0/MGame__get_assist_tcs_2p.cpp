/* Script accessor MGame.get_assist_tcs_2p (inferred from the symbol name): second player's TCS flag, setter when an argument is given, getter otherwise.
 * Same block as the ASM accessor (state at +0x10 of the handle from mGame__initHandleFromCast, second-player assist block at state+0x140) but the word at +0x58
 * of the block (state+0x198), i.e. the next flag after ASM's +0x54. Setter: (args[0] via vtable slot 0x58) != 0 into the word; getter: adhoc__boxInt boxes (word != 0)
 * and the result is assigned to ret with retain-new / release-old. TCS meaning inferred from the name. */
#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}
extern "C" void mGame__initHandleFromCast(void *);
extern "C" void mGameHandle__destroy(void *, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void MGame__get_assist_tcs_2p(s32 *ret, void *ctx, s32 argc, char **args) {
    s32 handle[4];
    s32 assistBlock;
    s32 newVal;
    s32 oldVal;
    mGame__initHandleFromCast(handle);
    assistBlock = *(s32 *)((char *)handle[0] + 0x10) + 0x140;
    mGameHandle__destroy(handle, 0x2);
    if (argc > 0) {
        *(s32 *)((char *)assistBlock + 0x58) = vcall_58((char *)(*(s32 *)(char *)args)) != 0;
    } else {
        adhoc__boxInt(handle, *(s32 *)((char *)assistBlock + 0x58) != 0);
        if (ret != handle) {
            newVal = handle[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *ret;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *ret = newVal;
        }
        HInt__dtor(handle, 0x2);
    }
}
