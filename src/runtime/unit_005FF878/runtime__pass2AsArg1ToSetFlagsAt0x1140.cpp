typedef int s32;

extern "C" void setFlagsAt0x1140(s32 arg0, s32 arg1, s32 arg2);

extern "C" void runtime__pass2AsArg1ToSetFlagsAt0x1140(s32 arg0, s32 arg1) {
    setFlagsAt0x1140(arg0, 2, arg1);
}
