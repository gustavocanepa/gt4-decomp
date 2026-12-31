#include "specdb_key.h"

extern "C" void func_003BB478(int arg0, SpecDbKey arg1);

extern "C" void func_003BB440(int arg0, int arg1) {
    int s0 = arg0;
    SpecDbKey v0 = func_00447C50((const char *)arg1);
    func_003BB478(s0, v0);
}
