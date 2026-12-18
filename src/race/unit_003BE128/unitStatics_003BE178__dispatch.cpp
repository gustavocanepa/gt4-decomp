extern char D_00621B08;
extern char D_00621B10;

extern "C" void func_00387B30(void *a0, void *a1);

extern "C" void unitStatics_003BE178__dispatch(int initialize, int priority) {
    if ((priority == 0xFFFF) && (initialize == 1)) {
        func_00387B30(&D_00621B08, &D_00621B10);
    }
}

extern "C" void unitStatics_00330800__initialize(void) {
    unitStatics_003BE178__dispatch(1, 0xFFFF);
}
