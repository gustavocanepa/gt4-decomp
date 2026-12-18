extern "C" void hArrayHandle__copyRetained(void *obj, int arg1);
extern "C" void func_005C5D18(void *obj, int arg1, void *arg2);
extern "C" void hArrayHandle__destroy(int obj, int arg1);

extern "C" char D_00448868[];

extern "C" void func_001474F8(int arg0, int arg1) {
    char buf[0x10];
    int s1 = arg0;
    int s0 = arg1;
    hArrayHandle__copyRetained(buf, s1);
    func_005C5D18(buf, s0, D_00448868);
    hArrayHandle__destroy(s1, 2);
}
