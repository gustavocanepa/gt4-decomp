extern "C" void MReaderBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *MRegionReader__vtable;

extern "C" void MRegionReader__dtor(void *self, int deleteFlags) {
    *(void **)self = &MRegionReader__vtable;
    MReaderBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
