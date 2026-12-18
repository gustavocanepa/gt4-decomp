extern "C" void RefHandle__destroy_0028BC08(void *arg0, int arg1);
extern "C" void func_005C1628(void *arg0);

extern "C" void RefHandle__destroy_00210710(void *arg0, int arg1) {
    RefHandle__destroy_0028BC08(arg0, 0);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
