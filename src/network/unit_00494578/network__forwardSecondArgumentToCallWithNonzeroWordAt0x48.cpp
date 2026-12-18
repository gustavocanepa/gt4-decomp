typedef int s32;

extern void network__callWithNonzeroWordAt0x48(s32);

void network__forwardSecondArgumentToCallWithNonzeroWordAt0x48(s32 a0, s32 a1)
{
    network__callWithNonzeroWordAt0x48(a1);
}
