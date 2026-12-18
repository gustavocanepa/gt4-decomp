extern "C" void MReaderBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *D_00662D00;

extern "C" void runtime__destroyAndDeleteIfOwned_005D5118(void *arg0, int arg1) {
    *(void **)arg0 = &D_00662D00;
    MReaderBase__dtor(arg0, 0);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
