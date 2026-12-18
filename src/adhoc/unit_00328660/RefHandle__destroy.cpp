extern "C" void RefCounter__release(int arg0);
extern "C" void func_005C1628(void *arg0);

extern "C" void RefHandle__destroy(int *arg0, int arg1) {
    int temp_v0 = *arg0;
    if (temp_v0 != 0) {
        RefCounter__release(temp_v0);
    }
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
