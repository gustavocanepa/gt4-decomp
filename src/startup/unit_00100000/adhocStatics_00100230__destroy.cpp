#include "types.h"

extern "C" void adhocStatics_00100230__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_00100230__destroy(void) {
    adhocStatics_00100230__dispatch(0, 0xFFFF);
}
