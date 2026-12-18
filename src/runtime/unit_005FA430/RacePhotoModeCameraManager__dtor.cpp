extern "C" void func_00377D20(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RacePhotoModeCameraManager__vtable;

extern "C" void RacePhotoModeCameraManager__dtor(void *self, int deleteFlags) {
    *(void **)self = &RacePhotoModeCameraManager__vtable;
    func_00377D20(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
