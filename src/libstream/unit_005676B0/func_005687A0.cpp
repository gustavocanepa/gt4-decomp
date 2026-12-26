/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Decodes a motion vector pair: per component a motion code (func_00568610), f-code residual bits
   when both are nonzero, reconstruction by func_005688C8 (the vertical one halved around it for
   field vectors), then a dual-prime delta (func_00568660) when mb->dmv.on is set. */
#include "libstream/mpeg_macroblock.h"
extern "C" short func_00568610(void);
extern "C" short func_00568660(void);
extern "C" int func_00563158(int n);
extern "C" void func_005688C8(int *mv, int fcode, int code, int resid);
extern "C" void func_005687A0(MpegMacroblockState *mb, int *mv, int fh, int fv) {
    int mvscale = mb->format.mvscale;
    MpegDualPrime *d = &mb->dmv;
    int code = func_00568610();
    int resid;
    if (fh && code) resid = func_00563158(fh);
    else resid = 0;
    func_005688C8(mv, fh, code, resid);
    if (d->on) d->dmvector[0] = func_00568660();
    code = func_00568610();
    if (fv && code) resid = func_00563158(fv);
    else resid = 0;
    if (mvscale) mv[1] >>= 1;
    func_005688C8(&mv[1], fv, code, resid);
    if (mvscale) mv[1] <<= 1;
    if (d->on) d->dmvector[1] = func_00568660();
}
