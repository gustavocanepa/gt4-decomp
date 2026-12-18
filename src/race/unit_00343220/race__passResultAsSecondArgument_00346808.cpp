extern "C" int func_003466B8(int arg0);
extern "C" void func_00346840(int arg0, int arg1);

extern "C" void race__passResultAsSecondArgument_00346808(int arg0, int arg1) {
    int s0 = arg0;
    int v0 = func_003466B8(arg1);
    func_00346840(s0, v0);
}
