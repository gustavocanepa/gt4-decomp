extern "C" int func_00447C50(int arg0);
extern "C" void func_003BB478(int arg0, int arg1);

extern "C" void race__passResultAsSecondArgument_003BB440(int arg0, int arg1) {
    int s0 = arg0;
    int v0 = func_00447C50(arg1);
    func_003BB478(s0, v0);
}
