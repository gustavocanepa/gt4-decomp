struct S { char pad[0x10]; int unk10; };
extern void func_00436B18(int);

void runtime__forwardWordAt0x10_005CC558(S *arg0)
{
    func_00436B18(arg0->unk10);
}
