/* Deleting destructor shape: stores the class's vtable pointer (D_00689D40) at +0x44, runs the base-class destructor libstream__resetVptrAndDeleteIfOwned_00572CF8, and frees the
 * object with func_005C1628 only when bit 0 of the flags argument is set (inferred from the generic ee-gcc 2.96 destructor pattern). */
extern "C" void libstream__resetVptrAndDeleteIfOwned_00572CF8(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *D_00689D40;

struct func_00574BA0_arg0 {
    char pad0[0x44];
    void *unk44;
};

extern "C" void libstream__destroyAndDeleteIfOwned_00574BA0(struct func_00574BA0_arg0 *self, int deleteFlag) {
    self->unk44 = &D_00689D40;
    libstream__resetVptrAndDeleteIfOwned_00572CF8(self, 0);
    if (deleteFlag & 1) {
        return func_005C1628(self);
    }
}
