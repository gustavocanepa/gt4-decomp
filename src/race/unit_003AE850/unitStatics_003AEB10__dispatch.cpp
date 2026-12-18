extern char D_00621880;

extern "C" void engine__clearWordPairAt0x4And0x0_00485C40(void *a0);
extern "C" void func_00485C50(void *a0, int a1);

extern "C" void unitStatics_003AEB10__dispatch(int initialize, int priority) {
    if (priority == 0xFFFF) {
        if (initialize == 1) {
            engine__clearWordPairAt0x4And0x0_00485C40(&D_00621880);
        }
        if (initialize == 0) {
            func_00485C50(&D_00621880, 2);
        }
    }
}

extern "C" void func_00330900(void) {
    unitStatics_003AEB10__dispatch(1, 0xFFFF);
}

extern "C" void func_00330910(void) {
    unitStatics_003AEB10__dispatch(0, 0xFFFF);
}
