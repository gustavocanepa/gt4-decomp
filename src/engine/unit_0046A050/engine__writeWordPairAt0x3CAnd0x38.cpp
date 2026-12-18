/* Setter: stores two 32-bit values at +0x38 and +0x3C (purpose unknown). Sibling of engine__writeWordPairAt0x34And0x30 (+0x30/+0x34). */
struct Obj {
    char pad0[0x38];
    int unk38;
    int unk3C;
};
extern "C" void engine__writeWordPairAt0x3CAnd0x38(Obj *self, int first, int second) {
    self->unk38 = first;
    self->unk3C = second;
}
