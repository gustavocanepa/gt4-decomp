extern "C" void func_003065F0(int arg0, void *arg1);
extern "C" void RefHandle__destroy_00310BF0(void *arg0, int arg1);
extern "C" void hScriptMethod__allocateHandle(void *arg0);

extern "C" void func_002F36A0(int arg0) {
    char buf[8];
    hScriptMethod__allocateHandle(buf);
    func_003065F0(arg0, buf);
    RefHandle__destroy_00310BF0(buf, 2);
}
