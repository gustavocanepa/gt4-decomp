#include "types.h"

struct Obj {
    char pad0[0x58];
    s32 unk58;
};

struct S_0025C2E0;

extern "C" s32 ui__testBit13At0x98(Obj *arg0);
extern "C" s32 ui__readWordAt0x58_0025C2E0(S_0025C2E0 *arg0);

extern "C" s32 func_0025C310(Obj *arg0)
{
    s32 var_s0;

    var_s0 = arg0->unk58;
    if (var_s0 != 0)
    {
        do
        {
            if (ui__testBit13At0x98((Obj *)var_s0) == 0)
            {
                return var_s0;
            }
            var_s0 = ui__readWordAt0x58_0025C2E0((S_0025C2E0 *)var_s0);
        } while (var_s0 != 0);
    }
    return 0;
}
