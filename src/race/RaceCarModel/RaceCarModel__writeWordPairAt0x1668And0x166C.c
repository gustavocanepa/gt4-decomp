#include "types.h"
#include "gt4/RaceCarModel.h"
void *memcpy(void *, const void *, unsigned int);

void RaceCarModel__writeWordPairAt0x1668And0x166C(struct RaceCarModel *arg0, s32 arg1) {
    arg0->unk1668 = arg1;
    arg0->unk166C = 0;
}
