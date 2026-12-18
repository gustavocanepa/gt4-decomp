#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char RaceEventQueue__vtable[];
struct RaceEventQueue {
    char unk_0[0x828];
    void * unk828;
};
s32 func_005C1628(struct RaceEventQueue *);     /* extern */

void RaceEventQueue__dtor(struct RaceEventQueue *self, s32 deleteFlags) {
    self->unk828 = (void *)(s32)RaceEventQueue__vtable;
    func_005760A8(self, 2);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
