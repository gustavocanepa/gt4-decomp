extern "C" void hVariableHandle__initRetained(void *arg0, void *arg1);
extern "C" void hModuleVariable__tryAssignHandle(void *arg0, void *arg1);

extern "C" void hModuleVariable__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    hVariableHandle__initRetained(s0, &local);
    hModuleVariable__tryAssignHandle(s0, s1);
}
