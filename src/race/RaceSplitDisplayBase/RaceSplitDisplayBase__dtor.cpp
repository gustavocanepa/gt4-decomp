struct S {
    int unk0;
};

extern void func_005C1628(S *);
extern int RaceSplitDisplayBase__vtable;

void RaceSplitDisplayBase__dtor(S *self, int deleteFlags)
{
    deleteFlags = deleteFlags & 1;
    self->unk0 = (int)&RaceSplitDisplayBase__vtable;
    if (deleteFlags)
    {
        func_005C1628(self);
        return;
    }
}
