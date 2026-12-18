extern "C" void RefHandle__destroy_00319308(void *arg0, int arg1);
extern "C" void func_005C1628(void *arg0);

extern "C" void RefHandle__destroy_00319B98(void *arg0, int arg1) {
    RefHandle__destroy_00319308(arg0, 0);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
