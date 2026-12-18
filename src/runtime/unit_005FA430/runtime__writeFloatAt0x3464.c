#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FAED8_arg0 {
    char pad0[0x3464];
    f32 unk3464;
};

void runtime__writeFloatAt0x3464(struct func_005FAED8_arg0 *arg0, f32 fparg0) {
    arg0->unk3464 = fparg0;
}
