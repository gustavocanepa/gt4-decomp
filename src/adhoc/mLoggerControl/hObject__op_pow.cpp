#include "types.h"

extern char HSymbol__OP_POW[];

extern "C" void hObject__send(s32 arg0, void *arg1, void *arg2);

extern "C" void hObject__op_pow(void *self, void *result, s32 *left) {
    hObject__send(*left, result, HSymbol__OP_POW);
}
