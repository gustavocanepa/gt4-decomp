extern char D_006454F0;

extern "C" void func_005720B8(void *a0);
extern "C" void func_00572148(void *a0, int a1);

extern "C" void unitStatics_004F0150__dispatch(int initialize, int priority) {
    if (priority == 0xFFFF) {
        if (initialize == 1) {
            func_005720B8(&D_006454F0);
        }
        if (initialize == 0) {
            func_00572148(&D_006454F0, 2);
        }
    }
}

extern "C" void func_00330900(void) {
    unitStatics_004F0150__dispatch(1, 0xFFFF);
}

extern "C" void func_00330910(void) {
    unitStatics_004F0150__dispatch(0, 0xFFFF);
}
