struct S { char pad[0x10]; int unk10; };
extern void func_00436AB8(int);

void runtime__forwardWordAt0x10_005CC520(S *arg0)
{
    func_00436AB8(arg0->unk10);
}
