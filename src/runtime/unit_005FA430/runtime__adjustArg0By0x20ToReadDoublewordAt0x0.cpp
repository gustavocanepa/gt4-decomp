typedef int s32;

extern "C" s32 race__readDoublewordAt0x0(s32 arg0);

extern "C" s32 runtime__adjustArg0By0x20ToReadDoublewordAt0x0(s32 arg0) {
    return race__readDoublewordAt0x0(arg0 + 0x20);
}
