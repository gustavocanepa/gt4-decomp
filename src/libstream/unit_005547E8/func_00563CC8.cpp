/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Parses the MPEG-2 picture coding extension field by field with the bit reader func_00563158 (4x4, 2, 2, 1, 1 bits
   into globals, four fields kept for the block decoder in D_00654DC8, an optional block behind a 1-bit flag). Fields
   stored through get() take their address in a saved register before the call, as the original. */
#include "libstream/block_request.h"

extern "C" int func_00563158(int n);
extern int D_00654DA8[4];
extern int D_00654DB8;
extern int D_00654DBC;
extern int D_00654DC0;
extern BlockRequest D_00654DC8;
static inline void get(int *dst, int n) { *dst = func_00563158(n); }
extern "C" void func_00563CC8(void) {
    D_00654DA8[0] = func_00563158(4);
    D_00654DA8[1] = func_00563158(4);
    D_00654DA8[2] = func_00563158(4);
    D_00654DA8[3] = func_00563158(4);
    int intra_dc_precision = func_00563158(2);
    get(&D_00654DB8, 2);
    get(&D_00654DBC, 1);
    get(&D_00654DC0, 1);
    func_00563158(1);
    int q_scale_type = func_00563158(1);
    int intra_vlc_format = func_00563158(1);
    int alternate_scan = func_00563158(1);
    func_00563158(1);
    func_00563158(1);
    func_00563158(1);
    if (func_00563158(1)) {
        func_00563158(1);
        func_00563158(3);
        func_00563158(1);
        func_00563158(7);
        func_00563158(8);
    }
    D_00654DC8.intra_dc_precision = intra_dc_precision;
    D_00654DC8.intra_vlc_format = intra_vlc_format;
    D_00654DC8.q_scale_type = q_scale_type;
    D_00654DC8.alternate_scan = alternate_scan;
}
