extern "C" void RefHandle__destroy_002FB1C0(void *arg0, int arg1);
extern "C" void func_005C1628(void *arg0);

extern "C" void RefHandle__destroy_0031C6E0(void *arg0, int arg1) {
    RefHandle__destroy_002FB1C0(arg0, 0);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
