#include "types.h"

extern "C" void unitStatics_00409898__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00409898__destroy(void) {
    unitStatics_00409898__dispatch(0, 0xFFFF);
}
