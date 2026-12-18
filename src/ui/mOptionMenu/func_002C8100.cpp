#include "types.h"
struct S { char p0[0xC4]; S *fC4; };
extern "C" S *ui__readWordAt0xA4_00206868(S *arg0);
extern "C" S *ui__readWordAt0x5C_0025C300(S *arg0);
extern "C" s32 ui__testBit13At0x98(S *arg0);

extern "C" S *func_002C8100(S *arg0, s32 arg1) {
    S *result = 0;
    S *s0;
    s32 s1;
    if (arg0->fC4 != 0) {
        s1 = 0;
        s0 = ui__readWordAt0xA4_00206868(arg0->fC4);
        while (s0 != 0) {
            if (ui__testBit13At0x98(s0) == 0) {
                if (s1 == arg1) {
                    break;
                }
                s1 += 1;
            }
            s0 = ui__readWordAt0x5C_0025C300(s0);
        }
        result = s0;
    }
    return result;
}
