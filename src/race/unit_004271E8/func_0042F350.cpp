#include "specdb_key.h"
#include "types.h"

struct Packet0042F350 { u8 kind; u8 a; u8 b; s32 value; s64 data; };

extern "C" void func_0042F0E0(void *self, Packet0042F350 *p);

extern "C" void func_0042F350(void *self, const char *arg, u8 a, u8 b, s32 value) {
    Packet0042F350 p;
    p.kind = 5;
    p.data = func_00447C50(arg);
    p.a = a;
    p.b = b;
    p.value = value;
    func_0042F0E0(self, &p);
}
