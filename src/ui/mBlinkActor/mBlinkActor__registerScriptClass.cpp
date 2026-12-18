#include "types.h"

extern s32 D_00619458;

extern "C" void mBlinkActor__InitClass(s32 arg0);

extern "C" void mBlinkActor__registerScriptClass(void) {
    mBlinkActor__InitClass(D_00619458);
}
