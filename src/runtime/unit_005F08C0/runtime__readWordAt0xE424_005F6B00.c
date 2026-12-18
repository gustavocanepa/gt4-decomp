#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F6B00_arg0 {
    char pad0[0xE424];
    s32 unkE424;
};

s32 runtime__readWordAt0xE424_005F6B00(struct func_005F6B00_arg0 *arg0) {
    return arg0->unkE424;
}
