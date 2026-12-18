struct Obj;

extern "C" void func_005A609C(Obj *arg0);

extern "C" void race__adjustArg0By0x150(char *arg0) {
    func_005A609C((Obj *)(arg0 + 0x150));
}
