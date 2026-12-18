typedef int s32;

extern s32 race__readWordAt0x50Via0x8OrZero(s32 a0);

s32 race__adjustArg0By0x10ToReadWordAt0x50Via0x8OrZero(s32 a0)
{
    return race__readWordAt0x50Via0x8OrZero(a0 + 0x10);
}
