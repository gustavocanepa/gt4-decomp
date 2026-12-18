#include "types.h"

extern char HSymbol__OP_UMINUS[];

extern "C" void hObject__send(s32 arg0, void *arg1, void *arg2);

extern "C" void hObject__op_uminus(void *self, void *result, s32 *left) {
    hObject__send(*left, result, HSymbol__OP_UMINUS);
}
