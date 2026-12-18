extern char D_006201D0;
extern char D_006201D8;

extern "C" void func_00387B30(void *a0, void *a1);

extern "C" void unitStatics_003392B8__dispatch(int initialize, int priority) {
    if ((priority == 0xFFFF) && (initialize == 1)) {
        func_00387B30(&D_006201D0, &D_006201D8);
    }
}

extern "C" void unitStatics_00330800__initialize(void) {
    unitStatics_003392B8__dispatch(1, 0xFFFF);
}
