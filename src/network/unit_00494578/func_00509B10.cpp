struct S { char data[100]; };
extern int D_00853538;
extern void (*D_0064A2F4)();
extern "C" void func_00506A98();
extern "C" int network__readWordFromGlobal0x64A30C() throw();
extern "C" int network__readWordFromGlobal0x64A308();
extern "C" int func_0050B460(int, int, int, void *);
extern "C" int func_00509B10(S s) {
    char buf[0x74];
    if (D_00853538 != 0) {
        if (network__readWordFromGlobal0x64A308() != 1) return -5;
        if (network__readWordFromGlobal0x64A30C() == 0) return -6;
        D_0064A2F4 = func_00506A98;
        return func_0050B460(1, 0xe6, 0x74, buf) == 0 ? 0 : -7;
    }
    return -5;
}
