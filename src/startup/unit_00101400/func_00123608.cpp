#include "types.h"

/* One graph sample, as func_00121DD0 steps through them. */
struct Sample {
    u16 unk0;
    char pad2[6];
};

extern "C" f32 func_00123608(Sample *arg0) {
    return ((f32)(arg0->unk0 >> 3) / 40.0f) * 3.6f;
}
