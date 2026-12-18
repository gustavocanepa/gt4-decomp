#include "types.h"
#include "gt4/GTSOUNDINSTRUMENTJAM.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char GTSOUNDINSTRUMENTJAM__vtable[];
struct GTSOUNDINSTRUMENT {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    void * unk1C;
};
s32 func_005C1628(struct GTSOUNDINSTRUMENTJAM *); /* extern */

void GTSOUNDINSTRUMENTJAM__dtor(struct GTSOUNDINSTRUMENTJAM *self, s32 deleteFlags) {
    self->unk1C_pvoid = (void *)(s32)GTSOUNDINSTRUMENTJAM__vtable;
    GTSOUNDINSTRUMENT__dtor((struct GTSOUNDINSTRUMENT *) self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
