/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Entry { char pad[0x10]; float value; char rest[0x1c]; };
struct Obj { char pad[0x30]; Entry *entries; };
extern "C" int race__returnZero_003DE198() throw() __attribute__((const));
extern "C" int race__readWordAt0x2C(Obj *, int) throw();
extern "C" int func_003DE1A0(Obj *self, int arg, float value) {
    int start = race__returnZero_003DE198();
    if (value < self->entries[start].value) return -1;
    int hi = race__readWordAt0x2C(self, arg);
    int lo = 0;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (value < self->entries[mid + start].value) hi = mid;
        else lo = mid + 1;
    }
    return lo - 1;
}
