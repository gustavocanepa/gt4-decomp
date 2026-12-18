typedef int s32;

extern "C" s32 ui__readWordAt0xA4_00206868(s32 arg0);
extern "C" s32 ui__readWordAt0x5C_0025C300(s32 arg0);
extern "C" s32 ui__testBit13At0x98(s32 arg0);
extern "C" s32 func_002662A0(s32 arg0);
extern "C" void ui__setBit6At0x9C(s32 arg0, s32 arg1);

extern "C" void func_002010E8(s32 arg0, s32 arg1) {
    s32 var_s0;

    var_s0 = ui__readWordAt0xA4_00206868(arg0);
    if (var_s0 != 0) {
        do {
            if ((ui__testBit13At0x98(var_s0) == 0) && (func_002662A0(var_s0) != 0)) {
                ui__setBit6At0x9C(var_s0, arg1);
            }
            var_s0 = ui__readWordAt0x5C_0025C300(var_s0);
        } while (var_s0 != 0);
    }
}
