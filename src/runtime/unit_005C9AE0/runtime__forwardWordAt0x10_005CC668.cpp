struct S { char pad[0x10]; int unk10; };
extern void func_00437228(int);

void runtime__forwardWordAt0x10_005CC668(S *arg0)
{
    func_00437228(arg0->unk10);
}
