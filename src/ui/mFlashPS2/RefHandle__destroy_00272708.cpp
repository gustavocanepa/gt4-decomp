extern "C" void RefHandle__destroy_00291048(void *arg0, int arg1);
extern "C" void func_005C1628(void *arg0);

extern "C" void RefHandle__destroy_00272708(void *arg0, int arg1) {
    RefHandle__destroy_00291048(arg0, 0);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
