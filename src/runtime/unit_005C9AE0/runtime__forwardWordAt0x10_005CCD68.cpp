struct S { char pad[0x10]; int unk10; };
extern void func_00436B68(int);

void runtime__forwardWordAt0x10_005CCD68(S *arg0)
{
    func_00436B68(arg0->unk10);
}
