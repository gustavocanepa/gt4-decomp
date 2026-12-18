#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FE550_arg0 {
    char pad0[0xF050];
    s32 unkF050;
};

void runtime__writeWordAt0xF050(struct func_005FE550_arg0 *arg0, s32 arg1) {
    arg0->unkF050 = arg1;
}
