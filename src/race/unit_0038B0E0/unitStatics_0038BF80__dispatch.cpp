extern char D_00621328;
extern char D_00621330;

extern "C" void func_00387B30(void *a0, void *a1);

extern "C" void unitStatics_0038BF80__dispatch(int initialize, int priority) {
    if ((priority == 0xFFFF) && (initialize == 1)) {
        func_00387B30(&D_00621328, &D_00621330);
    }
}

extern "C" void unitStatics_00330800__initialize(void) {
    unitStatics_0038BF80__dispatch(1, 0xFFFF);
}
