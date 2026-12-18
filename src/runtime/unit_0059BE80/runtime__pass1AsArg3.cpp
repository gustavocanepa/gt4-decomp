typedef int s32;

extern "C" void func_005B6CA8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

extern "C" void runtime__pass1AsArg3(s32 arg0, s32 arg1, s32 arg2) {
    func_005B6CA8(arg0, arg1, arg2, 1);
}
