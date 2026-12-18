struct S { char pad[0x10]; int unk10; };
extern void func_00437110(int);

void runtime__forwardWordAt0x10_005CBD20(S *arg0)
{
    func_00437110(arg0->unk10);
}
