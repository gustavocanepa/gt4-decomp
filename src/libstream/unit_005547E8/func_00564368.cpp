/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Polls the card/port state (func_005684E0) and classifies it; names are provisional. */
struct Status { int c; int b; int a; int err; char pad10[4]; int three; };
extern int D_00654DA0;
extern int D_00654DB8;
extern int D_00654DC0;
extern "C" int func_005684E0(int mode);
extern "C" int func_00563158(int arg0);

extern "C" int func_00564368(int *outFlags, int *outExtra, Status *st) {
    int *errOut = &st->err;
    int *threeOut = &st->three;
    int err = -0x27;
    int flags = func_005684E0(D_00654DA0);
    if (flags & 0xC) {
        if (D_00654DB8 == 3) {
            if (D_00654DC0 == 0) err = func_00563158(2);
            else err = 2;
        } else {
            err = func_00563158(2);
        }
    }
    int a, b;
    if (D_00654DB8 == 3) {
        int two = 2;
        int one = 1;
        if (err == one) a = two; else a = one;
        b = err == two;
    } else {
        a = err == 2 ? 2 : 1;
        b = 0;
    }
    int three = err == 3;
    int c = 0;
    if (!b) c = D_00654DB8 == 3;
    int extra;
    if (D_00654DB8 == 3 && D_00654DC0 == 0 && (flags & 3))
        extra = func_00563158(1);
    else
        extra = 0;
    *outFlags = flags;
    *outExtra = extra;
    *errOut = err;
    st->a = a;
    st->b = b;
    st->c = c;
    *threeOut = three;
    return 0;
}
