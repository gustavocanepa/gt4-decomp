/* Dispatches to ui__testBit6At0x9C when the field at +0xC4 is nonzero, otherwise to ui__testBit5At0x9C (the mirror image of func_002E95A0, which uses the opposite order).
 * What the callees do is unknown. */
extern int ui__testBit6At0x9C(int);
extern int ui__testBit5At0x9C(int);

struct func_002E95D0_arg0 {
    char pad0[0xC4];
    int unkC4;
};

int func_002E95D0(void *obj, int value)
{
    if (((struct func_002E95D0_arg0 *)obj)->unkC4 != 0) {
        return ui__testBit6At0x9C(value);
    }
    return ui__testBit5At0x9C(value);
}
