typedef int s32;

extern "C" void func_005A609C(s32 arg0);

extern "C" void race__adjustArg0By0x8_004434C8(s32 arg0) {
    func_005A609C(arg0 + 8);
}
