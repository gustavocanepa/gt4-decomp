#include "types.h"

extern "C" f32 func_00547BA8(s32 *a, s32 *b, s32 *c);

/* The value func_00547BA8 returns, with its second and third outputs; the first is not asked for. */
extern "C" f32 func_0033D928(s32 *b, s32 *c) {
    return func_00547BA8(0, b, c);
}
