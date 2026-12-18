extern "C" void CameraBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *SceneCameraBase__vtable;

extern "C" void SceneCameraBase__dtor(void *self, int deleteFlags) {
    *(void **)self = &SceneCameraBase__vtable;
    CameraBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
