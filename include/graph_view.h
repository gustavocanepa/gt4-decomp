#ifndef GT4_GRAPH_VIEW_H
#define GT4_GRAPH_VIEW_H

#include "types.h"

/* Graph sample stride is eight bytes. Three callbacks read the first halfword
 * and bytes 2 and 3; the remaining word's meaning is not established. */
struct GraphSample {
    u16 packed0;
    u8 field2, field3;
    u32 unknown4;
};
typedef f32 (*GraphSampleFn)(GraphSample *);

struct GraphColor { f32 rgba[4]; };
struct GraphGrid {
    GraphSample samples[2][0x4000];
    s32 count[2];
    f32 step;
};
struct GraphView {
    char pad0[0x2B4];
    GraphGrid *grid;
    char pad2b8[0x2D4 - 0x2B8];
    f32 left;
    char pad2d8[4];
    f32 right;
    char pad2e0[0x2E8 - 0x2E0];
    f32 f2E8;
    char pad2ec[0x308 - 0x2EC];
    f32 f308;
    s32 i30C;
};
struct GraphRow { char pad[0x1D0]; s32 hidden; };

#endif
