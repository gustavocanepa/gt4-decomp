typedef int s32;

extern s32 race__readWordAt0x8_0038D0B8(s32 a0);

s32 race__adjustArg0By0x10ToReadWordAt0x8(s32 a0)
{
    return race__readWordAt0x8_0038D0B8(a0 + 0x10);
}
