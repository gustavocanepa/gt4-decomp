#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_0069E298[];
void mAttributeDefine__construct(s32, s32);
void RefHandle__initRetained_003192D8(s32, s32 *);
s32 adhoc__allocateAligned(s32, s32, void *);
void mAttributeDefine__allocateHandle(s32 arg0, s32 arg1) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = adhoc__allocateAligned(0x10, 4, D_0069E298);
    mAttributeDefine__construct(temp_v0, arg1);
    sp[0] = temp_v0;
    RefHandle__initRetained_003192D8(arg0, sp);
}
