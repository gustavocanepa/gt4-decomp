extern char D_0064C880;

extern "C" void func_00574D78(void *a0);
extern "C" void func_00574DA8(void *a0, int a1);

extern "C" void unitStatics_00552550__dispatch(int initialize, int priority) {
    if (priority == 0xFFFF) {
        if (initialize == 1) {
            func_00574D78(&D_0064C880);
        }
        if (initialize == 0) {
            func_00574DA8(&D_0064C880, 2);
        }
    }
}

extern "C" void func_00330900(void) {
    unitStatics_00552550__dispatch(1, 0xFFFF);
}

extern "C" void func_00330910(void) {
    unitStatics_00552550__dispatch(0, 0xFFFF);
}
