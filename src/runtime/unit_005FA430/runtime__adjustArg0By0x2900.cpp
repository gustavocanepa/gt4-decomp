struct Obj;

extern "C" void func_003921A8(Obj *arg0);

extern "C" void runtime__adjustArg0By0x2900(char *arg0) {
    func_003921A8((Obj *)(arg0 + 0x2900));
}
