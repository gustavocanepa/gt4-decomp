#include "types.h"

extern s32 D_006198C0;

extern "C" void mMoveActor__InitClass(s32 arg0);

extern "C" void mMoveActor__registerScriptClass(void) {
    mMoveActor__InitClass(D_006198C0);
}
