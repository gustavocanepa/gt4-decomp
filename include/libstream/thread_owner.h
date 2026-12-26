#ifndef GT4_LIBSTREAM_THREAD_OWNER_H
#define GT4_LIBSTREAM_THREAD_OWNER_H
#include "libstream/thread.h"
struct Owner {
    char pad[0x94];
    Thread *task;
    StackWords stack;
    char pad2[4];
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual int v03();
};

extern "C" void func_004AD808(Owner *self);
#endif
