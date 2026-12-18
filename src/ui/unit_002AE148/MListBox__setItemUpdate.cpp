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
extern "C" void mListBox__initHandleFromCast(void *);
extern "C" void func_002B5438(s32, s32, s32);
extern "C" void mListBoxHandle__destroy(void *, s32);

struct MListBox__setItemUpdate_arg3 {
    char pad0[0x4];
    s32 unk4;
};

extern "C" void MListBox__setItemUpdate(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 v_s1;
    s32 v_s0;
    if (arg2 == 0x2) {
        mListBox__initHandleFromCast(buf0);
        v_s1 = buf0[0];
        v_s0 = vcall_58((char *)(*(s32 *)(char *)arg3));
        func_002B5438(v_s1, v_s0, vcall_58((char *)(((struct MListBox__setItemUpdate_arg3 *)arg3)->unk4)));
        mListBoxHandle__destroy(buf0, 0x2);
    }
}
