extern "C" void SceneCameraBase__structor_0(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *DevelopCamera__vtable;

extern "C" void DevelopCamera__dtor(void *self, int deleteFlags) {
    *(void **)self = &DevelopCamera__vtable;
    SceneCameraBase__structor_0(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
