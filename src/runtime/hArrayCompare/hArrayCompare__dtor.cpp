struct S {
    int unk0;
};

extern void func_005C1628(S *);
extern int hArrayCompare__vtable;

void hArrayCompare__dtor(S *self, int deleteFlags)
{
    deleteFlags = deleteFlags & 1;
    self->unk0 = (int)&hArrayCompare__vtable;
    if (deleteFlags)
    {
        func_005C1628(self);
        return;
    }
}
