#include "types.h"
extern char D_006235A8[];
s32 database__resolveTypedId(char *a, s32 b, s32 c);
void func_00449E10(s32 a, s32 b);
void func_00449DD8(s32 arg0, s32 arg1) {
    func_00449E10(arg0, database__resolveTypedId(D_006235A8, arg1, 0));
}
