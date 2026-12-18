extern "C" void RaceBasic__dtor(void *arg0, int arg1);
extern "C" void func_005C1628(void *arg0);

extern "C" void runtime__destroyAndDeleteIfOwned_005F3210(void *arg0, int arg1) {
    RaceBasic__dtor(arg0, 0);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
