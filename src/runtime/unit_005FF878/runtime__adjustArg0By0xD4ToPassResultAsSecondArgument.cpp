typedef int s32;

extern "C" void race__passResultAsSecondArgument_00346808(s32 arg0);

extern "C" void runtime__adjustArg0By0xD4ToPassResultAsSecondArgument(s32 arg0) {
    race__passResultAsSecondArgument_00346808(arg0 + 0xD4);
}
