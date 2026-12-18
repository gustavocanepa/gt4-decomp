extern "C" void func_003065F0(int arg0, void *arg1);
extern "C" void RefHandle__destroy_00310028(void *arg0, int arg1);
extern "C" void hScriptFunction__allocateHandle(void *arg0);

extern "C" void func_003067C0(int arg0) {
    char buf[8];
    hScriptFunction__allocateHandle(buf);
    func_003065F0(arg0, buf);
    RefHandle__destroy_00310028(buf, 2);
}
