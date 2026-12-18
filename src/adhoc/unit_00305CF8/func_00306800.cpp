extern "C" void func_003065F0(int arg0, void *arg1);
extern "C" void RefHandle__destroy_00311790(void *arg0, int arg1);
extern "C" void hStaticValue__allocateHandle(void *arg0);

extern "C" void func_00306800(int arg0) {
    char buf[8];
    hStaticValue__allocateHandle(buf);
    func_003065F0(arg0, buf);
    RefHandle__destroy_00311790(buf, 2);
}
