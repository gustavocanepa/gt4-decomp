typedef int s32;

extern s32 network__readWordAt0x48(s32 a0);

s32 runtime__adjustArg0By0x10ToReadWordAt0x48(s32 a0)
{
    return network__readWordAt0x48(a0 + 0x10);
}
