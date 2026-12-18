typedef int s32;

extern "C" void RefCounter__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void *func_0031E6D8(s32 arg0);

extern void *hInst__vtable;
extern void *mPop__vtable;

struct mPopDtorLayout {
    char pad0[0x4];
    void *unk4;
};

extern "C" void mPop__dtor(struct mPopDtorLayout *self, s32 deleteFlags) {
    self->unk4 = &mPop__vtable;
    func_0031E6D8(0);
    self->unk4 = &hInst__vtable;
    RefCounter__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 8, 4, "RefCounter");
    }
}
