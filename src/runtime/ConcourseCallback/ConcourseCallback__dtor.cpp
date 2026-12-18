extern "C" void engine__resetVptrAndDeleteIfOwned_004574A0(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *ConcourseCallback__vtable;

extern "C" void ConcourseCallback__dtor(void *self, int deleteFlags) {
    *(void **)self = &ConcourseCallback__vtable;
    engine__resetVptrAndDeleteIfOwned_004574A0(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
