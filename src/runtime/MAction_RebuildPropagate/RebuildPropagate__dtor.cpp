struct S {
    int unk0;
};

extern void func_005C1628(S *);
extern int MAction__vtable;

void RebuildPropagate__dtor(S *self, int deleteFlags)
{
    deleteFlags = deleteFlags & 1;
    self->unk0 = (int)&MAction__vtable;
    if (deleteFlags)
    {
        func_005C1628(self);
        return;
    }
}
