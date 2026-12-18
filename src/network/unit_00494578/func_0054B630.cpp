typedef int s32;

extern "C" void acquireLock(void *arg0);
extern "C" void releaseLock(void *arg0);
extern "C" s32 func_0054AB88(s32 arg0, s32 arg1);

extern void *D_0064C3E4;

extern "C" s32 func_0054B630(s32 arg0, s32 arg1) {
    acquireLock((char *)D_0064C3E4 + 0x34);
    s32 result = func_0054AB88(arg0, arg1);
    releaseLock((char *)D_0064C3E4 + 0x34);
    return result;
}
