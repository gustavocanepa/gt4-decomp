extern char D_008463B0;

extern "C" void func_004AEC68(void *a0);
extern "C" void func_004AECA0(void *a0, int a1);

extern "C" void unitStatics_0044CE20__dispatch(int initialize, int priority) {
    if (priority == 0xFFFF) {
        if (initialize == 1) {
            func_004AEC68(&D_008463B0);
        }
        if (initialize == 0) {
            func_004AECA0(&D_008463B0, 2);
        }
    }
}

extern "C" void func_00330900(void) {
    unitStatics_0044CE20__dispatch(1, 0xFFFF);
}

extern "C" void func_00330910(void) {
    unitStatics_0044CE20__dispatch(0, 0xFFFF);
}
