#include "types.h"
#include "gt4/RigidBodyManager.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_005C1628(void *);                      /* extern */
s32 func_005C1648(s32);                         /* extern */

extern char RigidBodyManager__vtable[];
extern char D_006D6054[];
extern char D_006D6060[];
void RigidBodyManager__dtor(struct RigidBodyManager *self, s32 deleteFlags) {
    s32 temp_v1;

    self->unk14 = (s32)RigidBodyManager__vtable;
    temp_v1 = self->unk0;
    if (temp_v1 != 0) {
        func_005C1648(temp_v1);
    }
    *(s32 *)D_006D6054 = 0;
    *(s32 *)D_006D6060 = 0;
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
