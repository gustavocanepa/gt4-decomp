extern "C" void race__destroyAndDeleteIfOwned_00378C50(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *D_0067AF48;

extern "C" void race__destroyAndDeleteIfOwned_0037E468(void *arg0, int arg1) {
    *(void **)arg0 = &D_0067AF48;
    race__destroyAndDeleteIfOwned_00378C50(arg0, 0);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
