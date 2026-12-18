#include "types.h"

extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mGame__vtable;

struct Obj {
    virtual ~Obj();
};

struct mGame {
    void *vfield;
    void *vptr;
    s32 unk8;
    s32 unkC;
    Obj *p;
    s32 owns;
};

extern "C" void mGame__dtor(mGame *self, s32 deleteFlags) {
    self->vptr = &mGame__vtable;
    if (self->owns != 0) {
        Obj *t = self->p;
        self->p = 0;
        delete t;
        self->owns = 0;
    }
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x18, 4, "RefCounter");
    }
}
