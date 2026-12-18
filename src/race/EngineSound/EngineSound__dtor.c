#include "types.h"
#include "gt4/EngineSound.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char EngineSound__vtable[];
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
s32 func_005C1628(struct EngineSound *);        /* extern */

void EngineSound__dtor(struct EngineSound *self, s32 deleteFlags) {
    self->unk1C = (void *)(s32)EngineSound__vtable;
    GTSOUNDINSTRUMENT__dtor((struct GTSOUNDINSTRUMENT *) self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
