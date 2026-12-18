#include "types.h"

extern "C" void adhocStatics_00100230__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_00100230__initialize(void) {
    adhocStatics_00100230__dispatch(1, 0xFFFF);
}
