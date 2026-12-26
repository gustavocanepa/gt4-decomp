typedef int s32;

#include "disc_file_state.h"


extern "C" void func_004B3BA0(DiscBlockPool *arg0, s32 arg1, char *start, unsigned size) {
    arg0->blockSize = arg1;
    arg0->start = 0;
    arg0->size = 0;
    arg0->count = 0;
    arg0->word10 = 0;
    return func_004B3BE8(arg0, arg1, start, size);
}
