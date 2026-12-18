#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 DynamicsConductor__dtor(void *, s32);             /* extern */
s32 RaceLicenseBGM__dtor(void *, s32);             /* extern */
s32 func_003BC6A0();                            /* extern */
s32 RaceLicenseDisplay__dtor(void *, s32);             /* extern */
s32 RacePause__dtor(void *, s32);             /* extern */
s32 ResultLicense__dtor(void *, s32);             /* extern */
s32 RaceSolitaire__dtor(void *, s32);             /* extern */
s32 LicenseConcourse__dtor(void *, s32);             /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char RaceLicense__vtable[];
extern char DynamicsConductorLicense__vtable[];
struct DynamicsConductorLicense__structor_0_temp_v1 {
    char pad0[0x10140];
    s32 unk10140;
};

struct RaceLicenseDtorLayout {
    char pad0[0x64];
    s32 unk64;
};

void RaceLicense__dtor(void *self, s32 deleteFlags) {
    struct DynamicsConductorLicense__structor_0_temp_v1 *temp_v1;

    ((struct RaceLicenseDtorLayout *)self)->unk64 = (s32)RaceLicense__vtable;
    func_003BC6A0();
    LicenseConcourse__dtor(self + 0x24E5C, 2);
    ResultLicense__dtor(self + 0x24838, 2);
    temp_v1 = self + 0x146F0;
    temp_v1->unk10140 = (s32)DynamicsConductorLicense__vtable;
    DynamicsConductor__dtor(temp_v1, 0);
    RaceLicenseDisplay__dtor(self + 0x10368, 2);
    RaceLicenseBGM__dtor(self + 0xF178, 2);
    RacePause__dtor(self + 0xF140, 2);
    RaceSolitaire__dtor(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
