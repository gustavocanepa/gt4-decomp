#include "types.h"

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 toInt(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}
extern "C" void MKeyEvent__script_init(void *, void *, s32);
extern "C" void mKeyPressEvent__initHandleFromCast(void *, void *);
extern "C" void mKeyPressEventHandle__destroy(void *, s32);

struct KeyPressEvent {
    char pad0[0x30];
    s32 repeat;
};
struct KeyPressArguments {
    char pad0[0x18];
    s32 repeatArgument;
};

extern "C" void MKeyPressEvent__script_init(s32 *result, void *receiver, s32 argc, char **argv) {
    s32 eventHandle[4];
    s32 event;
    if (argc == 0x7) {
        MKeyEvent__script_init(result, receiver, 0x6);
        mKeyPressEvent__initHandleFromCast(eventHandle, receiver);
        event = eventHandle[0];
        ((struct KeyPressEvent *)event)->repeat = toInt((char *)(((struct KeyPressArguments *)argv)->repeatArgument)) != 0;
        mKeyPressEventHandle__destroy(eventHandle, 0x2);
    }
}
