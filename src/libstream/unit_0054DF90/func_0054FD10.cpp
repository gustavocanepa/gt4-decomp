#include "types.h"

struct func_00564988_a0;
extern "C" s32 libstream__readWordAt0x18_00564988(struct func_00564988_a0 *a0);

extern "C" s32 D_0064C4C4;

struct func_0054FD10_a0 {
    char pad[0xC];
    struct func_00564988_a0 *child;
};

extern "C" s32 func_0054FD10(struct func_0054FD10_a0 *a0) {
    if (D_0064C4C4 == 0) return 0;
    return libstream__readWordAt0x18_00564988(a0->child);
}
