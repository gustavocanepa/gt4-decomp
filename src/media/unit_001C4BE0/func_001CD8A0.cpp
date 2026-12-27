#include "types.h"

extern "C" const char *func_001CC958(void);
extern "C" char *func_005A609C(char *dst, const char *src);
extern "C" void func_001CBE60(char *dst, long key, s32 n);

extern "C" void func_001CD8A0(long key, s32 kind, char *out) {
    func_005A609C(out, func_001CC958());
    out += 0xC;
    *out++ = kind;
    func_001CBE60(out, key, 7);
}
