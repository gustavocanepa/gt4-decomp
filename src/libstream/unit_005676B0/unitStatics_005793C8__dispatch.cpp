extern char D_00874D50;

extern "C" void func_005792D8(void *a0);

extern "C" void unitStatics_005793C8__dispatch(int initialize, int priority) {
    if ((priority == 0xFFFF) && (initialize == 1)) {
        func_005792D8(&D_00874D50);
    }
}
