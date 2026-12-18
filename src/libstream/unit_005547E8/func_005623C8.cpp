extern "C" char D_00654D40[];

extern "C" void acquireLock(void *lock);
extern "C" void func_00577F80(void *arg);
extern "C" int func_0058DC88(void *a0, void *a1, void *a2);
extern "C" void func_00562618(void *a0, int *a1);
extern "C" void releaseLock(void *lock);

extern "C" int func_005623C8(void *arg0, void *arg1, void *arg2) {
    int local;
    int sp4;

    acquireLock(D_00654D40);
    while (func_0058DC88(arg0, arg1, arg2) != 0) {
        func_00577F80(&local);
    }
    func_00562618(&local, &sp4);
    releaseLock(D_00654D40);
    return sp4;
}
