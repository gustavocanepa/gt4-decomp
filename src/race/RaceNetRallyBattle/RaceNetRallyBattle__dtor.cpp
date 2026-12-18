/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

extern char RaceNetRallyBattle__vtable[];
extern char DynamicsConductorSinglePlayer__vtable[];

struct Slot { char b[8]; };
struct Res { char b[0x4F8]; };
struct Obj {
    char pad0[0x64];
    char *vt;
    char pad1[0x125C0 - 0x68];
    char blk[0x22708 - 0x125C0];
    Slot slots[6];
    Res res;
};

extern "C" void DynamicsConductor__dtor(void *, s32);
extern "C" void func_00393738(void *, int);
extern "C" void RaceNetSinglePlayer__dtor(void *, s32);
extern "C" void ResultArcade__dtor(void *, int);
extern "C" void func_005C1628(void *) throw();

extern "C" void RaceNetRallyBattle__dtor(Obj *self, s32 flags) {
    Slot *arr = self->slots;
    self->vt = RaceNetRallyBattle__vtable;
    ResultArcade__dtor((char *)self + 0x22738, 2);
    if (arr != 0) {
        Slot *p = arr + 6;
        if (arr != p) {
            do {
                p--;
                func_00393738(p, 2);
            } while (arr != p);
        }
    }
    char *q = (char *)self + 0x125C0;
    *(char **)(q + 0x10140) = DynamicsConductorSinglePlayer__vtable;
    DynamicsConductor__dtor(q, 0);
    RaceNetSinglePlayer__dtor(self, 0);
    if ((flags & 1) == 0) return;
    return func_005C1628(self);
}
