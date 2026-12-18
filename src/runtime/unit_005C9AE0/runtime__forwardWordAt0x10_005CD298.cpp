struct S { char pad[0x10]; int unk10; };
extern void func_00436740(int);

void runtime__forwardWordAt0x10_005CD298(S *arg0)
{
    func_00436740(arg0->unk10);
}
