extern char D_00621FD8;
extern char D_00621FE0;

extern "C" void func_00387B30(void *a0, void *a1);

extern "C" void unitStatics_003EFB18__dispatch(int initialize, int priority) {
    if ((priority == 0xFFFF) && (initialize == 1)) {
        func_00387B30(&D_00621FD8, &D_00621FE0);
    }
}

extern "C" void unitStatics_00330800__initialize(void) {
    unitStatics_003EFB18__dispatch(1, 0xFFFF);
}
