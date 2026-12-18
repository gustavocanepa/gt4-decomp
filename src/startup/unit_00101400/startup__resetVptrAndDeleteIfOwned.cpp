/* Deleting destructor shape: stores the class's vtable pointer (D_0065A100) at +0x0, calls no base-class destructor, and frees the
 * object with func_005C1628 only when bit 0 of the flags argument is set (inferred from the generic ee-gcc 2.96 destructor pattern). */
struct S {
    int unk0;
};

extern void func_005C1628(S *);
extern int D_0065A100;

void startup__resetVptrAndDeleteIfOwned(S *self, int deleteFlag)
{
    deleteFlag = deleteFlag & 1;
    self->unk0 = (int)&D_0065A100;
    if (deleteFlag)
    {
        func_005C1628(self);
        return;
    }
}
