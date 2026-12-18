extern "C" void race__destroyAndDeleteIfOwned_00379C50(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *D_0067A9E8;

extern "C" void race__destroyAndDeleteIfOwned_0037CE58(void *arg0, int arg1) {
    *(void **)arg0 = &D_0067A9E8;
    race__destroyAndDeleteIfOwned_00379C50(arg0, 0);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
