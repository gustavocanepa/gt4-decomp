typedef int s32;

extern "C" void func_005A6AB0(void *arg0, void *arg1, s32 arg2);

extern "C" void race__adjustArg0By0x8_0043AF08(void *arg0, void *arg1) {
    func_005A6AB0((char *)arg0 + 8, arg1, 0x20);
}
