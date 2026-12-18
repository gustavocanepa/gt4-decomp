struct S {
    int unk0;
};

extern void func_005C1628(S *);
extern int hArrayCompare__vtable;

void hArrayCompare__resetVptrAndDeleteIfOwned_005C9AA8(S *arg0, int arg1)
{
    arg1 = arg1 & 1;
    arg0->unk0 = (int)&hArrayCompare__vtable;
    if (arg1)
    {
        func_005C1628(arg0);
        return;
    }
}
