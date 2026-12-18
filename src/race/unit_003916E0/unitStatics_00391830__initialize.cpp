#include "types.h"

extern "C" void unitStatics_00391830__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00391830__initialize(void) {
    unitStatics_00391830__dispatch(1, 0xFFFF);
}
