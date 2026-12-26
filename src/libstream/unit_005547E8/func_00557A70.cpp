#include "libstream/motion_platform.h"

extern "C" void func_00576788(s32 a0);
extern "C" void func_005767C0(s32 a0);
extern char D_00872280[];

extern "C" void func_00557A70(MotionPlatform *self, void (*callback)(void *), void *arg) {
    s32 lock = (s32)D_00872280;
    func_00576788(lock);
    self->callback = callback;
    self->callbackArg = arg;
    func_005767C0(lock);
}
