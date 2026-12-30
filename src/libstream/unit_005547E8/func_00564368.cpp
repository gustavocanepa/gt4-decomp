/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Reads macroblock type through the IPU and the motion/DCT mode bits from the stream.
 * The independently reconstructed #200/#368 body predates the separate MSSG-derived
 * #272 proposal. Field names follow the shared decoder layout; inferred from callers. */
#include "libstream/mpeg_macroblock.h"
extern int D_00654DA0;
extern int D_00654DB8;
extern int D_00654DC0;
extern "C" int func_005684E0(int mode);
extern "C" int func_00563158(int arg0);

extern "C" int func_00564368(int *macroblockType, int *dctType, MpegMacroblockState *st) {
    int *motionTypeOut = &st->motion_type;
    int *dualPrimeOut = &st->dmv.on;
    int motionType = -0x27;
    int macroblockFlags = func_005684E0(D_00654DA0);
    if (macroblockFlags & 0xC) {
        if (D_00654DB8 == 3) {
            if (D_00654DC0 == 0) motionType = func_00563158(2);
            else motionType = 2;
        } else {
            motionType = func_00563158(2);
        }
    }
    int vectorCount, vectorFormat;
    if (D_00654DB8 == 3) {
        int two = 2;
        int one = 1;
        if (motionType == one) vectorCount = two; else vectorCount = one;
        vectorFormat = motionType == two;
    } else {
        vectorCount = motionType == 2 ? 2 : 1;
        vectorFormat = 0;
    }
    int dualPrime = motionType == 3;
    int verticalScale = 0;
    if (!vectorFormat) verticalScale = D_00654DB8 == 3;
    int dct;
    if (D_00654DB8 == 3 && D_00654DC0 == 0 && (macroblockFlags & 3))
        dct = func_00563158(1);
    else
        dct = 0;
    *macroblockType = macroblockFlags;
    *dctType = dct;
    *motionTypeOut = motionType;
    st->format.motion_vector_count = vectorCount;
    st->format.mv_format = vectorFormat;
    st->format.mvscale = verticalScale;
    *dualPrimeOut = dualPrime;
    return 0;
}
