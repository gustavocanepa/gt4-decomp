extern char D_00621518;

extern "C" void engine__clearWordPairAt0x4And0x0_0048F270(void *a0);
extern "C" void engine__destroyAndDeleteIfOwned_0048F2B0(void *a0, int a1);

extern "C" void unitStatics_003A2718__dispatch(int initialize, int priority) {
    if (priority == 0xFFFF) {
        if (initialize == 1) {
            engine__clearWordPairAt0x4And0x0_0048F270(&D_00621518);
        }
        if (initialize == 0) {
            engine__destroyAndDeleteIfOwned_0048F2B0(&D_00621518, 2);
        }
    }
}

extern "C" void func_00330900(void) {
    unitStatics_003A2718__dispatch(1, 0xFFFF);
}

extern "C" void func_00330910(void) {
    unitStatics_003A2718__dispatch(0, 0xFFFF);
}
