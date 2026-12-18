extern "C" void func_004574A0(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *PitmanCallback__vtable;

extern "C" void PitmanCallback__dtor(void *self, int deleteFlags) {
    *(void **)self = &PitmanCallback__vtable;
    func_004574A0(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
