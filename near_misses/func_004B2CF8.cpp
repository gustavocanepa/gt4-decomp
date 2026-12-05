/* NOT MATCHING: 5 of 14 instructions differ. Not part of the build. */
struct Record {
    int a;
    int b;
    int c;
    int d;
    char name[0x42];
};
extern "C" void *func_005A48D8(void *dst, int c, unsigned int n);

extern "C" void *func_004B2CF8(Record *r, int a, int b, int c, int d) {
    r->a = a;
    r->b = b;
    r->c = c;
    r->d = d;
    r->name[0] = 0;
    return func_005A48D8(r->name + 1, 0, 0x41);
}
