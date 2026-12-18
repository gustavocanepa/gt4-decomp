typedef int s32;

extern "C" void acquireLock(s32 arg0);
extern "C" void releaseLock(s32 arg0);
extern "C" void func_0057CB80(s32 arg0, s32 arg1);

extern "C" void func_0055EF08(s32 arg0, s32 arg1) {
    acquireLock(arg0);
    func_0057CB80(arg0 + 0x40, arg1 + 8);
    releaseLock(arg0);
}
