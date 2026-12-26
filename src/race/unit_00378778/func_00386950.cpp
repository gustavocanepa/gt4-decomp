#include "types.h"
struct Driver;
struct Car;

extern "C" s32 func_0035A458(void *arg0);
extern "C" void func_004013E8(Driver *arg0, Car *arg1);
extern "C" void func_00403260(Driver *arg0, Car *arg1);

extern "C" void func_00386950(Driver *arg0, Car *arg1) {
    s32 r;

    r = func_0035A458(arg1);
    if (r != 0) {
        if (r == 1) {
            return func_004013E8(arg0, arg1);
        }
    }
    return func_00403260(arg0, arg1);
}
