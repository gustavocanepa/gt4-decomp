struct Obj;

extern "C" void releaseLock(Obj *arg0);

extern "C" void runtime__adjustArg0By0x1CToReleaseLock(char *arg0) {
    releaseLock((Obj *)(arg0 + 0x1C));
}
