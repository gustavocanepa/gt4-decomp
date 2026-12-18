typedef int s32;

extern "C" s32 ui__readWordAt0xA4_00206868(void);
extern "C" s32 ui__readWordAt0x5C_0025C300(s32 arg0);
extern "C" s32 ui__testBit13At0x98(s32 arg0);

extern "C" s32 func_00208308(void)
{
    s32 var_s0;

    var_s0 = ui__readWordAt0xA4_00206868();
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
