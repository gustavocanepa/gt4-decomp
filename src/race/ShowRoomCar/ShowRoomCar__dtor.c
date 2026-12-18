#include "types.h"
#include "gt4/ShowRoomCar.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 free(s32);                         /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char ShowRoomCar__vtable[];
void ShowRoomCar__dtor(struct ShowRoomCar *self, s32 deleteFlags) {
    s32 temp_v1;

    self->unk8 = (s32)ShowRoomCar__vtable;
    temp_v1 = self->unk0;
    if (temp_v1 != 0) {
        free(temp_v1);
    }
    self->unk4 = 0;
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
