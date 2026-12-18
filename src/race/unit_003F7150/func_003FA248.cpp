struct Race { char pad[0x1003e]; short count; };
unsigned char race__readU8At0xF85C(Race *);
short func_003FA248(Race *r)
{
    int n = race__readU8At0xF85C(r);
    int v;
    if (n == 0)
        return 0;
    v = r->count;
    if (v < n * 60) {
        int w = v + 1;
        r->count = w;
        v = w;
    }
    return v;
}
