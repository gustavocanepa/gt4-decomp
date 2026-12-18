extern "C" void MReaderBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *MboolReader__vtable;

extern "C" void MboolReader__dtor(void *self, int deleteFlags) {
    *(void **)self = &MboolReader__vtable;
    MReaderBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
