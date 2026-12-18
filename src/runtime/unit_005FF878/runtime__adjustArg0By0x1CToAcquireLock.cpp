struct Obj;

extern "C" void acquireLock(Obj *arg0);

extern "C" void runtime__adjustArg0By0x1CToAcquireLock(char *arg0) {
    acquireLock((Obj *)(arg0 + 0x1C));
}
