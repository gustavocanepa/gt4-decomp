extern "C" void libstream__destroyAndDeleteIfOwned_005763E8(void *arg0, int arg1);
extern "C" void func_005C1628(void *arg0);

extern "C" void func_00574DA8(void *arg0, int arg1) {
    libstream__destroyAndDeleteIfOwned_005763E8(arg0, 2);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
