/* Dispatches to ui__testBit3At0x9C when the field at +0xC4 is nonzero, otherwise to ui__testBit4At0x9C, passing the argument through and returning the result.
 * What the two callees do is unknown. */
extern int ui__testBit3At0x9C(int);
extern int ui__testBit4At0x9C(int);

struct func_002E9540_arg0 {
    char pad0[0xC4];
    int unkC4;
};

int func_002E9540(void *obj, int value)
{
    if (((struct func_002E9540_arg0 *)obj)->unkC4 != 0) {
        return ui__testBit3At0x9C(value);
    }
    return ui__testBit4At0x9C(value);
}
