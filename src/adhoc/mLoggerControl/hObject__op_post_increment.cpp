#include "types.h"

extern char HSymbol__OP_POST_INCREMENT[];

extern "C" void hObject__send(s32 arg0, void *arg1, void *arg2);

extern "C" void hObject__op_post_increment(void *self, void *result, s32 *left) {
    hObject__send(*left, result, HSymbol__OP_POST_INCREMENT);
}
