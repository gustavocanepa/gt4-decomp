extern "C" void RacePS2Base__dtor(void *, void *);
extern "C" void DynamicsConductor__dtor(void *, int);
extern "C" void func_00377D20(void *, int);
extern "C" void PhotoModeInput__dtor(void *, int);
extern "C" void free(int) throw();
extern "C" void func_005C1628(void *) throw();
extern char RacePhotoMode__vtable[];
extern char RacePhotoModeCameraManager__vtable[];
extern char DynamicsConductorSinglePlayer__vtable[];
extern "C" void RacePhotoMode__dtor(char *self, int flags) {
    *(int *)(self + 0x64) = (int)RacePhotoMode__vtable;
    free(*(int *)(self + 0x1E658));
    {
        char *p = self + 0x1E680;
        *(int *)p = (int)RacePhotoModeCameraManager__vtable;
        func_00377D20(p, 0);
    }
    PhotoModeInput__dtor(self + 0x1E548, 2);
    {
        char *p = self + 0xE400;
        *(int *)(p + 0x10140) = (int)DynamicsConductorSinglePlayer__vtable;
        DynamicsConductor__dtor(p, 0);
    }
    RacePS2Base__dtor(self, 0);
    if (flags & 1) return func_005C1628(self);
}
