#include "libstream/thread.h"

extern "C" int func_005785F0(int priority) {
    priority = priority + 0x40;
    if (priority < 2) priority = 2;
    int result = 0x7E;
    if (priority < 0x80) result = priority;
    return result;
}
