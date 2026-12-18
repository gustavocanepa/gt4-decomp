struct Obj;

extern "C" void func_003B05B8(Obj *arg0);

extern "C" void runtime__adjustArg0By0x7E0(char *arg0) {
    func_003B05B8((Obj *)(arg0 + 0x7E0));
}
