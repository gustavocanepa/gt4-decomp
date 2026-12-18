struct S { char pad[0x10]; int unk10; };
extern void func_004367E0(int);

void runtime__forwardWordAt0x10_005CBCF0(S *arg0)
{
    func_004367E0(arg0->unk10);
}
