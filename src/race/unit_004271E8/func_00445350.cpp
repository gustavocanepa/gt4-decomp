#include "types.h"

struct Obj {
    s64 unk0;
} __attribute__((aligned(8)));

extern char D_006235A8;

extern "C" const char *func_00443E60(void *arg0, s64 arg1);

extern "C" const char *func_00445350(Obj *arg0) {
    return func_00443E60(&D_006235A8, arg0->unk0);
}
