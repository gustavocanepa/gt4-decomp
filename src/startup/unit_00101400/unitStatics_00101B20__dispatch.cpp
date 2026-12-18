extern char D_006D67B0;

extern "C" void func_00574D78(void *a0);
extern "C" void func_00574DA8(void *a0, int a1);

extern "C" void unitStatics_00101B20__dispatch(int initialize, int priority) {
    if (priority == 0xFFFF) {
        if (initialize == 1) {
            func_00574D78(&D_006D67B0);
        }
        if (initialize == 0) {
            func_00574DA8(&D_006D67B0, 2);
        }
    }
}

extern "C" void func_00330900(void) {
    unitStatics_00101B20__dispatch(1, 0xFFFF);
}

extern "C" void func_00330910(void) {
    unitStatics_00101B20__dispatch(0, 0xFFFF);
}
