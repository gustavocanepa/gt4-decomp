/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

struct Owner;
extern "C" void func_004AD018(void *);

struct Owner {
    char pad[0x94];
    Thread *task;
    MemoryRange stack;
    char pad2[4];
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual int v03();
};

extern "C" void func_004AD808(Owner *self)
{
    self->task = func_005750C0(self->stack, self->v03());
    self->task->callback.arg = self;
    self->task->callback.entry = func_004AD018;
}
