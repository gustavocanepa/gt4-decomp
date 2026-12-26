/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

#include "disc_file_state.h"
extern char D_00689418[];
extern char D_00851188[];
void *func_004B3B88(void *);

void func_004B37D0(DiscLoadObject *self, char *a, unsigned b) {
    self->vtbl = (DiscLoadVEntry *)D_00689418;
    self->memory = 0;
    self->size = 0;
    self->descriptor = D_00851188;
    func_004B3B88(&self->pool);
    func_004B3840(self, a, b);
}
