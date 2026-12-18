#include "types.h"
#include "gt4/hBuiltinAttribute.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void RefHandle__destroy_00309378(void *, s32);
void *RefHandle__initEmpty_0030BB18(void *);
void hBuiltinAttribute__virtual_09(struct hBuiltinAttribute *arg0, s32 arg1, s32 arg2) {
    s32 sp[4];
    RefHandle__initEmpty_0030BB18(sp);
    arg0->unk10_fn(sp, arg1, 1, arg2);
    RefHandle__destroy_00309378(sp, 2);
}
