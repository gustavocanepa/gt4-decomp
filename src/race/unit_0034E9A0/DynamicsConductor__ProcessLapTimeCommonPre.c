#include "types.h"
#include "gt4/DynamicsConductorBattle2P.h"
void *memcpy(void *, const void *, unsigned int);

s32 func_0034C210(void *);                          /* extern */
s32 func_003C0E78(s32);                             /* extern */
s32 race__readWordAt0xF8BC(void *);                          /* extern */

void DynamicsConductor__ProcessLapTimeCommonPre(struct DynamicsConductorBattle2P *arg0) {
    s32 temp_s1;

    if (func_003C0E78(arg0->unk0) != 0) {
        temp_s1 = race__readWordAt0xF8BC(arg0);
        if (func_0034C210(arg0) != 0) {
            arg0->unkF8C0 = temp_s1;
        }
        arg0->unkF898 = (s32) (temp_s1 - arg0->unkF8C0);
    }
}
