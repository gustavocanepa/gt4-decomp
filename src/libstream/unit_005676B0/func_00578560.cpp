#include "types.h"

extern "C" u64 func_005B8450(void);

/* Microseconds since start-up: the bus clock count (147.456 MHz) times 125 / 18432. */
extern "C" u64 func_00578560(void) {
    return func_005B8450() * 0x7D / 0x4800;
}
