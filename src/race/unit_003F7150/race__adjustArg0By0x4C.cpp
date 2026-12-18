typedef int s32;

extern "C" void func_005F5040(s32 arg0);

extern "C" void race__adjustArg0By0x4C(char *arg0) {
    func_005F5040((s32)(arg0 + 0x4C));
}
