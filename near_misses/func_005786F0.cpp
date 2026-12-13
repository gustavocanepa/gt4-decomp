/* NOT MATCHING: 6 of 43 instructions differ. Not part of the build. */
/* Teardown of an object: calls a stored callback, releases a handle, then either finishes pending work or defers it, and frees an owned item.
   The argument arrives as a 32-bit int that the code converts to a pointer (the sll by 0).
   func_00574EE8 takes only the object: retail leaves $a1 = 1 from the shared delay slot and fills its jal slot with a nop.
   Left (6 rows): the prologue's daddu + sll $s0, $s0, 0 truncation, which no 2.96 or 2.9 profile emits (dsll32/dsra32
   instead; see knowledge/gt4.md, open blockers). */
struct Callback { void (*fn)(int); int arg; };
struct Obj {
    char pad0[0x30]; int handle; char pad34[4];
    Callback cb;
    int active; int pending; int owned;
};
extern "C" int func_00578618(int);
extern "C" void func_005ADB30(int, int);
extern "C" void func_005786A8(Obj *, int);
extern "C" void func_00574EE8(Obj *);
extern "C" void func_00575DA0(int);
extern "C" void func_005ADAE0();
extern "C" void func_005786F0(unsigned long addr) {
    Obj *self = (Obj *)(int)addr;
    int owned = 0;
    Callback *cb = &self->cb;
    cb->fn(cb->arg);
    func_005ADB30(func_00578618(self->handle), 1);
    if (self->active) {
        if (self->pending) {
            self->pending = 0;
            owned = self->owned;
        }
        func_005786A8(self, 1);
    } else {
        func_00574EE8(self);
    }
    if (owned) func_00575DA0(owned);
    func_005ADAE0();
}
