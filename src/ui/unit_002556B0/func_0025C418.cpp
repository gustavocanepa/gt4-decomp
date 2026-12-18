#include "types.h"

struct func_0025C418_arg0 {
    char pad0[0x5C];
    s32 unk5C;
};

extern "C" s32 ui__testBit13At0x98(s32 arg0);
extern "C" s32 ui__readWordAt0x5C_0025C300(s32 arg0);

extern "C" s32 func_0025C418(struct func_0025C418_arg0 *arg0)
{
    s32 var_s0;

    var_s0 = arg0->unk5C;
    if (var_s0 != 0)
    {
        do
        {
            if (ui__testBit13At0x98(var_s0) == 0)
            {
                return var_s0;
            }
            var_s0 = ui__readWordAt0x5C_0025C300(var_s0);
        } while (var_s0 != 0);
    }
    return 0;
}
