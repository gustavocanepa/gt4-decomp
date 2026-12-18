struct S { char pad[0x14]; int unk14; };
extern void ui__callWithNonzeroWordAt0x14(int);

void ui__forwardWordAt0x14ToCallWithNonzeroWordAt0x14(S *arg0)
{
    ui__callWithNonzeroWordAt0x14(arg0->unk14);
}
