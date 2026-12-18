extern char D_00846390;
extern char D_006A6FE0;

extern "C" void func_0057B168(void *a0, void *a1);

extern "C" void unitStatics_00448D20__dispatch(int initialize, int priority) {
    if ((priority == 0xFFFF) && (initialize == 1)) {
        func_0057B168(&D_00846390, &D_006A6FE0);
    }
}

extern "C" void unitStatics_00330800__initialize(void) {
    unitStatics_00448D20__dispatch(1, 0xFFFF);
}
