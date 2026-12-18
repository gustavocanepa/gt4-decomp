/* Script accessor MGame.get_assist_asm_2p (inferred from the symbol name): getter and setter of the second player's ASM driving-aid flag.
 * The game state is the object at +0x10 of the handle from mGame__initHandleFromCast; the second-player assist block starts at state+0x140 and the flag is the word at +0x54
 * of that block (state+0x194). With argc > 0 it stores (args[0] via vtable slot 0x58) != 0 there; otherwise it boxes (flag != 0) with adhoc__boxInt and assigns it to ret.
 * ASM meaning is inferred from the name only. The 1P variant uses the block at +0xD8. */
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

extern "C" void MGame__get_assist_asm_2p(s32 *ret, void *ctx, s32 argc, char **args) {
    s32 handle[4];
    s32 assistBlock;
    s32 newVal;
    s32 oldVal;
    mGame__initHandleFromCast(handle);
    assistBlock = *(s32 *)((char *)handle[0] + 0x10) + 0x140;
    mGameHandle__destroy(handle, 0x2);
    if (argc > 0) {
        *(s32 *)((char *)assistBlock + 0x54) = vcall_58((char *)(*(s32 *)(char *)args)) != 0;
    } else {
        adhoc__boxInt(handle, *(s32 *)((char *)assistBlock + 0x54) != 0);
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
