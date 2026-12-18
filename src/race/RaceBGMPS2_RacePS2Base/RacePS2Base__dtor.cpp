#include "types.h"

struct Elem { s32 a, b; };
struct Vec { char pad[4]; Elem *begin; Elem *end; };

extern "C" void free(void *) throw();
extern "C" void func_005C1628(void *) throw();
extern "C" void func_004768C0(Elem *);
extern "C" void race__destroyAndDeleteIfOwned_00398A00(void *, s32);
extern "C" void RaceBGMPS2__dtor(void *, s32);
extern "C" void ErrorEventView__dtor(void *, s32);
extern "C" void func_003CC750(void *, s32);
extern "C" void func_003EFBB8(void *, s32);
extern "C" void RigidBodyManager__dtor(void *, s32);
extern "C" void ParticleManager__dtor(void *, s32);
extern "C" void func_003E74E0(void *, s32);
extern "C" void func_003B8070(void *, s32);
extern "C" void RaceBase__dtor(void *, s32);

extern char RacePS2Base__vtable[];

extern "C" void RacePS2Base__dtor(char *self, s32 deleteFlags) {
    Elem *dead[4];
    *(char **)(self + 0x64) = RacePS2Base__vtable;
    free(*(void **)(self + 0xD98));
    free(*(void **)(self + 0xD94));
    void *p = *(void **)(self + 0xE3B0);
    dead[0] = (Elem *)p;
    if (p) free(p);
    Vec *v = (Vec *)(self + 0xE350);
    Elem *b = v->begin;
    Elem *end = v->end;
    Elem *e = b;
    dead[0] = b;
    if (e != end) {
        do {
            func_004768C0(e);
            e++;
        } while (e != end);
    }
    if (v->begin) free(v->begin);
    race__destroyAndDeleteIfOwned_00398A00(self + 0xE170, 2);
    RaceBGMPS2__dtor(self + 0xCF88, 2);
    ErrorEventView__dtor(self + 0xCF68, 2);
    func_003CC750(self + 0x3628, 2);
    func_003EFBB8(self + 0x3624, 2);
    RigidBodyManager__dtor(self + 0x35E8, 2);
    ParticleManager__dtor(self + 0x3238, 2);
    func_003E74E0(self + 0x31D0, 2);
    func_003B8070(self + 0xDA0, 2);
    RaceBase__dtor(self, 0);
    if (deleteFlags & 1) func_005C1628(self);
}
