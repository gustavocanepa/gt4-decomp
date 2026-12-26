#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

struct RelocAsset;
struct RelocAsset *func_00498B28(struct RelocAsset *);

s32 func_00473718(s32 arg0, s32 arg1) {
    func_00498B28((struct RelocAsset *)arg1);
    return arg1;
}
