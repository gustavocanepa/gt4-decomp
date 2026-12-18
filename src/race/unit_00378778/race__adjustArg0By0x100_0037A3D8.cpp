typedef int s32;

extern "C" void func_004A7698(s32 arg0);

extern "C" void race__adjustArg0By0x100_0037A3D8(s32 arg0) {
    func_004A7698(arg0 + 0x100);
}
