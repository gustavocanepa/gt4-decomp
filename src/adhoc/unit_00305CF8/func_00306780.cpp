extern "C" void func_003065F0(int arg0, void *arg1);
extern "C" void RefHandle__destroy_0032CF10(void *arg0, int arg1);
extern "C" void hBuiltinFunction__allocateHandle(void *arg0);

extern "C" void func_00306780(int arg0) {
    char buf[8];
    hBuiltinFunction__allocateHandle(buf);
    func_003065F0(arg0, buf);
    RefHandle__destroy_0032CF10(buf, 2);
}
