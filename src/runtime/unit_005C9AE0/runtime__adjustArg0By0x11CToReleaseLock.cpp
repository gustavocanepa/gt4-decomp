typedef int s32;

extern "C" void releaseLock(s32 arg0);

extern "C" void runtime__adjustArg0By0x11CToReleaseLock(s32 arg0) {
    releaseLock(arg0 + 0x11C);
}
