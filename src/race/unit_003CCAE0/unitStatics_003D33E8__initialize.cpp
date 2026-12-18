#include "types.h"

extern "C" void unitStatics_003D33E8__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003D33E8__initialize(void) {
    unitStatics_003D33E8__dispatch(1, 0xFFFF);
}
