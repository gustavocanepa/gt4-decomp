#include "types.h"

extern "C" void func_00578908(s32 arg0);
extern "C" void libstream__passZeroAsArg1_00578AF0(s32 arg0);

extern s32 D_00619030;

extern "C" void mUpdateContextPS2__virtual_50(void) {
    func_00578908(D_00619030);
    libstream__passZeroAsArg1_00578AF0(D_00619030);
    D_00619030 = 0;
}
