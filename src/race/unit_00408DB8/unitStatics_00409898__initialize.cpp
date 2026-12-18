#include "types.h"

extern "C" void unitStatics_00409898__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00409898__initialize(void) {
    unitStatics_00409898__dispatch(1, 0xFFFF);
}
