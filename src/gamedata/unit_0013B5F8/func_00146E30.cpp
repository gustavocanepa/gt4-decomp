extern "C" void hArrayHandle__copyRetained(void *obj, int arg1);
extern "C" void hArrayCompare__structor_0(void *obj, const char *name, int arg2);
extern "C" void hArrayHandle__destroy(int obj, int arg1);

extern "C" char D_00146950[];

extern "C" void func_00146E30(int arg0, int arg1) {
    char buf[0x10];
    int s1 = arg0;
    int s0 = arg1;
    hArrayHandle__copyRetained(buf, s1);
    hArrayCompare__structor_0(buf, D_00146950, s0);
    hArrayHandle__destroy(s1, 2);
}
