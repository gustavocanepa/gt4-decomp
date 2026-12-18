typedef int s32;

extern "C" void releaseLock(s32 arg0);

extern "C" void runtime__adjustArg0By0x8ToReleaseLock(s32 arg0) {
    releaseLock(arg0 + 8);
}
