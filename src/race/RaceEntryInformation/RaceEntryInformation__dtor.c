#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char RaceEntryInformation__vtable[];
struct RaceEntryInformation {
    char unk_0[0x178];
    s32 unk178;
    void * unk17C;
};
s32 func_005C1628(struct RaceEntryInformation *); /* extern */

void RaceEntryInformation__dtor(struct RaceEntryInformation *self, s32 deleteFlags) {
    self->unk17C = (void *)(s32)RaceEntryInformation__vtable;
    SPEC_DATABASE__CarEquipments__setVariationOrder((s32) self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
