struct S { char pad[0x10]; int unk10; };
extern void func_00437288(int);

void runtime__forwardWordAt0x10_005CC6A0(S *arg0)
{
    func_00437288(arg0->unk10);
}
