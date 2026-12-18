struct S { char pad[0x10]; int unk10; };
extern void func_00436898(int);

void runtime__forwardWordAt0x10_005CCE90(S *arg0)
{
    func_00436898(arg0->unk10);
}
