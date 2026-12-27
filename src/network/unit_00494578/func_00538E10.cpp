#include "network_memory.h"

extern "C" int func_00538E10(void *(*allocate)(int size), void (*release)(void *block)) {
    D_0064B714 = allocate;
    D_0064B71C = release;
    return 0;
}
