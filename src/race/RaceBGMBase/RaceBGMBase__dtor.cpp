struct S {
    char pad[0x4];
    int unk4;
};

extern void func_005C1628(S *);
extern int RaceBGMBase__vtable;

void RaceBGMBase__dtor(S *self, int deleteFlags)
{
    deleteFlags = deleteFlags & 1;
    self->unk4 = (int)&RaceBGMBase__vtable;
    if (deleteFlags)
    {
        func_005C1628(self);
        return;
    }
}
