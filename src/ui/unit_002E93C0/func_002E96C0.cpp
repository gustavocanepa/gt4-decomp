struct R { char pad[8]; float f8, fC; };
struct S { char pad[0xC4]; int fC4; };
extern "C" R *ui__add0x44ToInput_0025BF60(S *self);

extern "C" void func_002E96C0(S *self, float *a, float *b) {
    R *r = ui__add0x44ToInput_0025BF60(self);
    if (self->fC4 != 0) {
        *a = r->f8;
        *b = r->fC;
    } else {
        *a = r->fC;
        *b = r->f8;
    }
}
