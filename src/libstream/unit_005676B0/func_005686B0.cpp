/* Reads the motion vectors of a macroblock for prediction direction s (0 forward, 1 backward). A single
 * vector is copied to the second slot; otherwise each of the two is preceded by its field select bit. */
#include "libstream/mpeg_macroblock.h"
extern "C" int func_00563158(int);
extern "C" void func_005687A0(MpegMacroblockState *, int *, int, int);
extern "C" int func_005686B0(MpegMacroblockState *mb, int s, int h_r_size, int v_r_size) {
    if (mb->format.motion_vector_count == 1) {
        func_005687A0(mb, mb->PMV[0][s], h_r_size, v_r_size);
        mb->PMV[1][s][0] = mb->PMV[0][s][0];
        mb->PMV[1][s][1] = mb->PMV[0][s][1];
    } else {
        mb->motion_vertical_field_select[0][s] = func_00563158(1);
        func_005687A0(mb, mb->PMV[0][s], h_r_size, v_r_size);
        mb->motion_vertical_field_select[1][s] = func_00563158(1);
        func_005687A0(mb, mb->PMV[1][s], h_r_size, v_r_size);
    }
    return 0;
}
