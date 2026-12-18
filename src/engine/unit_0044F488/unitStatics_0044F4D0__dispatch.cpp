extern char DRIVERSUPPORT_NAME__parameter_;

extern "C" void func_0044F528(void *a0);

extern "C" void unitStatics_0044F4D0__dispatch(int initialize, int priority) {
    if ((priority == 0xFFFF) && (initialize == 1)) {
        func_0044F528(&DRIVERSUPPORT_NAME__parameter_);
    }
}
