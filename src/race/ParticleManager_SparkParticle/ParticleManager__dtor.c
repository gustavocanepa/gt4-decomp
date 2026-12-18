#include "types.h"
#include "gt4/ParticleManager.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_005C1628(void *);                      /* extern */

extern char ParticleManager__vtable[];
void ParticleManager__dtor(struct ParticleManager *self, s32 deleteFlags) {
    self->unk3AC = (s32)ParticleManager__vtable;
    func_005C1628(self->unk0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
