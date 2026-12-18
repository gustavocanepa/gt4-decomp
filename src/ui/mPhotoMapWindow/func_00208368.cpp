typedef int s32;

extern "C" s32 ui__readWordAt0xA8_00206870(void);
extern "C" s32 ui__readWordAt0x58_0025C2E0(s32 arg0);
extern "C" s32 ui__testBit13At0x98(s32 arg0);

extern "C" s32 func_00208368(void)
{
    s32 var_s0;

    var_s0 = ui__readWordAt0xA8_00206870();
    if (var_s0 != 0)
    {
        do
        {
            if (ui__testBit13At0x98(var_s0) == 0)
            {
                return var_s0;
            }
            var_s0 = ui__readWordAt0x58_0025C2E0(var_s0);
        } while (var_s0 != 0);
    }
    return 0;
}
