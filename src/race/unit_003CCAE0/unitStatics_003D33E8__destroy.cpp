#include "types.h"

extern "C" void unitStatics_003D33E8__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003D33E8__destroy(void) {
    unitStatics_003D33E8__dispatch(0, 0xFFFF);
}
