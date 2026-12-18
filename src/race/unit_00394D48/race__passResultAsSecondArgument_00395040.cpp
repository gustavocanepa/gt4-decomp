extern "C" int func_00447C78(int arg0);
extern "C" void func_00394ED8(int arg0, int arg1);

extern "C" void race__passResultAsSecondArgument_00395040(int arg0, int arg1) {
    int s0 = arg0;
    int v0 = func_00447C78(arg1);
    func_00394ED8(s0, v0);
}
