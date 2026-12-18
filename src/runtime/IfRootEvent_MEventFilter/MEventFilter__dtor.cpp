struct S {
    int unk0;
};

extern void func_005C1628(S *);
extern int MEventFilter__vtable;

void MEventFilter__dtor(S *self, int deleteFlags)
{
    deleteFlags = deleteFlags & 1;
    self->unk0 = (int)&MEventFilter__vtable;
    if (deleteFlags)
    {
        func_005C1628(self);
        return;
    }
}
