extern "C" void func_003065F0(int arg0, void *arg1);
extern "C" void RefHandle__destroy_0032BA00(void *arg0, int arg1);
extern "C" void hAttribute__allocateHandle(void *arg0);

extern "C" void func_002F3790(int arg0) {
    char buf[8];
    hAttribute__allocateHandle(buf);
    func_003065F0(arg0, buf);
    RefHandle__destroy_0032BA00(buf, 2);
}
