struct S { char pad[0x10]; int unk10; };
extern void func_004369C0(int);

void runtime__forwardWordAt0x10_005CC3D8(S *arg0)
{
    func_004369C0(arg0->unk10);
}
