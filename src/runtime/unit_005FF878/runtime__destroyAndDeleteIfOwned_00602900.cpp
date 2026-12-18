extern "C" void race__resetVptrAndDeleteIfOwned_0043A408(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *D_00687AA0;

extern "C" void runtime__destroyAndDeleteIfOwned_00602900(void *arg0, int arg1) {
    *(void **)arg0 = &D_00687AA0;
    race__resetVptrAndDeleteIfOwned_0043A408(arg0, 0);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
