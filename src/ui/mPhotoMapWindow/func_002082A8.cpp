#include "types.h"

extern "C" s32 ui__readWordAt0xA4_00206860(void);
extern "C" s32 ui__readWordAt0x5C_0025C2F8(s32 arg0);
extern "C" s32 ui__testBit13At0x98(s32 arg0);

extern "C" s32 func_002082A8(void)
{
    s32 var_s0;

    var_s0 = ui__readWordAt0xA4_00206860();
    if (var_s0 != 0)
    {
        do
        {
            if (ui__testBit13At0x98(var_s0) == 0)
            {
                return var_s0;
            }
            var_s0 = ui__readWordAt0x5C_0025C2F8(var_s0);
        } while (var_s0 != 0);
    }
    return 0;
}
