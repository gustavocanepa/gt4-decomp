struct S { char pad[0x10]; int unk10; };
extern void func_00436640(int);

void runtime__forwardWordAt0x10_005CD278(S *arg0)
{
    func_00436640(arg0->unk10);
}
