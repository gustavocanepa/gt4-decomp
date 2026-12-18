extern "C" void race__destroyAndDeleteIfOwned_00400BF0(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *D_0067B840;

extern "C" void race__destroyAndDeleteIfOwned_00384388(void *arg0, int arg1) {
    *(void **)arg0 = &D_0067B840;
    race__destroyAndDeleteIfOwned_00400BF0(arg0, 0);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
