/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread_owner.h"

struct Owner;
extern "C" void func_004AD018(void *);

extern "C" void func_004AD808(Owner *self)
{
    self->task = func_005750C0(self->stack, self->v03());
    self->task->callback.arg = self;
    self->task->callback.entry = func_004AD018;
}
