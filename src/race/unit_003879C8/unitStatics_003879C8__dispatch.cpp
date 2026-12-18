extern char D_006212F8;
extern char D_00621300;

extern "C" void func_00387B30(void *a0, void *a1);

extern "C" void unitStatics_003879C8__dispatch(int initialize, int priority) {
    if ((priority == 0xFFFF) && (initialize == 1)) {
        func_00387B30(&D_006212F8, &D_00621300);
    }
}

extern "C" void unitStatics_00330800__initialize(void) {
    unitStatics_003879C8__dispatch(1, 0xFFFF);
}
