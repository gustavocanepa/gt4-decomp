#include "gt4/RaceOnboardTachometer.h"
typedef int s32;

extern void *RaceOnboardTachometer__vtable;
extern "C" void *RaceRoundTachometerBase__structor_0(void *);
extern "C" void *race__writeFloatPairAt0x3CAnd0x38(void *, float, float);
extern "C" void *func_003BE818(void *, float, float);
extern "C" void *func_003BE828(void *, float, float);
extern "C" void *race__adjustArg0By0x86C(void *, const char *);

extern "C" void RaceOnboardTachometer__structor_0(struct RaceOnboardTachometer *arg0) {
    RaceRoundTachometerBase__structor_0(arg0);
    arg0->unk14 = &RaceOnboardTachometer__vtable;
    race__writeFloatPairAt0x3CAnd0x38(arg0, -1.0000000298f, 15.0000002384f);
    func_003BE818(arg0, 60.0000009537f, 1.0000000298f);
    arg0->unk88C = 0.683333292603f;
    func_003BE828(arg0, 84.0000019073f, 304.000007629f);
    arg0->unk50 = -0.309699989855f;
    arg0->unk54 = 0.961299970746f;
    race__adjustArg0By0x86C(arg0, "rev_"); return;
}
