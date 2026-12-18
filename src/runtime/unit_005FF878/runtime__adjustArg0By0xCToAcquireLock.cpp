typedef int s32;

extern "C" void acquireLock(s32 arg0);

extern "C" void runtime__adjustArg0By0xCToAcquireLock(s32 arg0) {
    acquireLock(arg0 + 0xC);
}
