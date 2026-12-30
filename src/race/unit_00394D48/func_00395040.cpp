#include "specdb_key.h"

extern "C" void func_00394ED8(int arg0, unsigned long arg1);

extern "C" void func_00395040(int arg0, int arg1) {
    int s0 = arg0;
    SpecDbKey v0 = func_00447C78((const char *)arg1);
    func_00394ED8(s0, v0);
}
