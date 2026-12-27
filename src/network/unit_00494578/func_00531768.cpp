#include "network_memory.h"

struct Blk {
    void *(*allocate)(int size);
    int f4;
    void (*release)(void *block);
};

extern "C" int func_00538E28(int arg0);

extern "C" int func_00531768(struct Blk *arg0) {
    if (arg0 == 0) {
        return 0x17;
    }
    if (func_00538E10(arg0->allocate, arg0->release) != 0) {
        return 0x16;
    }
    return (func_00538E28(arg0->f4) == 0) ? 0 : 0x16;
}
