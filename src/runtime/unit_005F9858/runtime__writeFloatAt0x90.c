#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F98B8_arg0 {
    char pad0[0x90];
    f32 unk90;
};

void runtime__writeFloatAt0x90(struct func_005F98B8_arg0 *arg0, f32 fparg0) {
    arg0->unk90 = fparg0;
}
