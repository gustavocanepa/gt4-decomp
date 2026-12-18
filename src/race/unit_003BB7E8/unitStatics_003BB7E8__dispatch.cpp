extern char RaceInformation__random;

extern "C" void func_005792D8(void *a0);

extern "C" void unitStatics_003BB7E8__dispatch(int initialize, int priority) {
    if ((priority == 0xFFFF) && (initialize == 1)) {
        func_005792D8(&RaceInformation__random);
    }
}
