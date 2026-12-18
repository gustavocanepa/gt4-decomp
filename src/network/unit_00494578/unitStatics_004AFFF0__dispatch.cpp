extern char D_0084D5A0;

extern "C" void libstream__forwardToClearWordPairAt0x4And0x0(void *a0);
extern "C" void func_005760A8(void *a0, int a1);

extern "C" void unitStatics_004AFFF0__dispatch(int initialize, int priority) {
    if (priority == 0xFFFF) {
        if (initialize == 1) {
            libstream__forwardToClearWordPairAt0x4And0x0(&D_0084D5A0);
        }
        if (initialize == 0) {
            func_005760A8(&D_0084D5A0, 2);
        }
    }
}

extern "C" void func_00330900(void) {
    unitStatics_004AFFF0__dispatch(1, 0xFFFF);
}

extern "C" void func_00330910(void) {
    unitStatics_004AFFF0__dispatch(0, 0xFFFF);
}
