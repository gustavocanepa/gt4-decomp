typedef int s32;
typedef unsigned int u32;

s32 func_0058D140(s32 arg0)
{
    int packed;
    int factor;
    unsigned char correction;
    u32 value;

    packed = (int)(arg0 & 0xFF);
    factor = 6;

    do {
        value = packed;
    } while (0);

    return (value - (correction =
        (factor = (value >> 4) * factor))) & 0xFF;
}
