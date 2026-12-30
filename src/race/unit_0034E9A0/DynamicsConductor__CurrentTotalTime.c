#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct DynamicsConductor {
    char pad0[0xF898];
    u32 unkF898;
};

u32 DynamicsConductor__CurrentTotalTime(struct DynamicsConductor *arg0) {
    return (u32) arg0->unkF898 / 3U;
}
