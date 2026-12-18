/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned char u8;
struct Ios {
    void *sb;           /* 0x00 */
    void *tie;          /* 0x04 */
    char pad8[8];
    unsigned long long flags; /* 0x10 */
    char pad18[2];
    u8 state;           /* 0x1A */
};
struct Stream { Ios *ios; };
extern "C" void *libio__ostream__flush(void *);
extern "C" int libio__istream__skip_ws(Stream *);
/* istream::ipfx0(): the no-lookahead form of ipfx. */
extern "C" int func_00614828(Stream *is) {
    Ios *ios = is->ios;
    if (ios->state) {
        ios->state |= 2;
        return 0;
    }
    if (ios->tie) libio__ostream__flush(ios->tie);
    if ((int)(is->ios->flags & 1)) return libio__istream__skip_ws(is);
    return 1;
}
