/* Deleting destructor shape: stores the class's vtable pointer (D_00689890) at +0x8, runs the base-class destructor libstream__resetVptrAndDeleteIfOwned_0057CA38, and frees the
 * object with func_005C1628 only when bit 0 of the flags argument is set (inferred from the generic ee-gcc 2.96 destructor pattern). */
typedef int s32;

extern "C" void libstream__resetVptrAndDeleteIfOwned_0057CA38(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *D_00689890;

struct func_00610B30_arg0 {
    char pad0[0x8];
    void *unk8;
};

extern "C" void runtime__destroyAndDeleteIfOwned_00610B30(struct func_00610B30_arg0 *self, s32 deleteFlag) {
    self->unk8 = &D_00689890;
    libstream__resetVptrAndDeleteIfOwned_0057CA38(self, 0);
    if (deleteFlag & 1) {
        return func_005C1628(self);
    }
}
