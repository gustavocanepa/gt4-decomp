typedef int s32;

extern "C" s32 func_00441300(s32 arg0);

extern "C" s32 runtime__forwardSecondArgument(s32 arg0, s32 arg1) {
    return func_00441300(arg1);
}
