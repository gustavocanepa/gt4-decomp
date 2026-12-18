extern char D_008434F0;
extern char D_006201B0;
extern char D_006201B8;

extern "C" void func_005792D8(void *a);
extern "C" void func_00387B30(void *a, void *b);

extern "C" void unitStatics_003385D0__dispatch(int initialize, int priority) {
    if (priority == 0xFFFF && initialize == 1) {
        func_005792D8(&D_008434F0);
    }
    if (priority == 0xFFFF && initialize == 1) {
        func_00387B30(&D_006201B0, &D_006201B8);
    }
}

extern "C" void func_00338620(void) {
    unitStatics_003385D0__dispatch(1, 0xFFFF);
}
