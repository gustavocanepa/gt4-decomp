#include "types.h"
#include "race/driver_animation.h"

extern "C" void func_00386BF8(Driver *arg0, Car *arg1);

extern "C" void func_003F71C8(Car *arg0) {
    func_00386BF8((Driver *)((char *)arg0 + 0x9A0), arg0);
}
