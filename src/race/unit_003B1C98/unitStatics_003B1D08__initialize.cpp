#include "types.h"

extern "C" void unitStatics_003B1D08__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003B1D08__initialize(void) {
    unitStatics_003B1D08__dispatch(1, 0xFFFF);
}
