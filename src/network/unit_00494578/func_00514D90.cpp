/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Unpacks a network message (sibling of func_00514AA8): after a 2-byte id copied byte by byte, the 4-byte type at
 * +10 selects the layout. Type 2 fills a 0x21C-byte record and type 6 a 0x1D0-byte record from fixed-size block
 * copies of the payload, each field present only when its flag bit is set, before handing the record on. The
 * do { } while (0) around the body, the 'n' constant and the signed byte copies of the id reproduce the original's
 * scheduling and the rotation of block-move scratch registers. */
struct H2 { char b[2]; };
struct W4 { char b[4]; };
struct B16 { char b[16]; };
struct B20 { char b[20]; };
struct B100 { char b[100]; };
struct PA { H2 h0; W4 w2; char pad6[2]; W4 w8; W4 wc; W4 flags; B100 d14; B100 d78; H2 lenDC; char strDE[102]; W4 w144; W4 w148; B20 b14C; char pad160[0x14]; B16 q174[4]; H2 len1B4; char str1B6[0x66]; };
struct PB { H2 h0; W4 w2; char pad6[2]; W4 w8; W4 wc; char pad10[4]; B100 d14; char pad[0x1D0-0x78]; };
extern "C" void *func_005A48D8(void *, int, unsigned);
extern "C" void *func_005A4724(void *, const void *, unsigned);
extern int (*D_0064A300)(int, int, int, void *);

extern "C" short func_00514D90(int a0, int a1, int a2, char *p) {
    short id = 0;
    PA a;
    PB b;
    int type;
    int n = 2;
    do {
    int c0 = ((signed char *)p)[0];
    int c1 = ((signed char *)p)[1];
    ((signed char *)&id)[0] = c0;
    ((signed char *)&id)[1] = c1;
    *(W4 *)&type = *(W4 *)(p + 10);
    p += 2;
    switch (type) {
    default: n = 0; break;
    case 2:
        func_005A48D8(&a, 0, sizeof(PA));
        *(short *)&a.h0 = id;
        a.w2 = *(W4 *)p; p += 4;
        a.w8 = *(W4 *)p; p += 4;
        a.wc = *(W4 *)p; p += 4;
        a.flags = *(W4 *)p; p += 4;
        a.d14 = *(B100 *)p; p += 100;
        if (*(int *)&a.flags & 2) { a.d78 = *(B100 *)p; p += 100; }
        if (*(int *)&a.flags & 4) {
            a.lenDC = *(H2 *)p; p += 2;
            func_005A4724(a.strDE, p, *(short *)&a.lenDC);
            p += *(short *)&a.lenDC;
        }
        if (*(int *)&a.flags & 8) { a.w144 = *(W4 *)p; p += 4; }
        if (*(int *)&a.flags & 16) { a.w148 = *(W4 *)p; p += 4; a.b14C = *(B20 *)p; p += 20; }
        if (*(int *)&a.flags & 32) {
            a.q174[0] = *(B16 *)p; p += 16;
            a.q174[1] = *(B16 *)p; p += 16;
            a.q174[2] = *(B16 *)p; p += 16;
            a.q174[3] = *(B16 *)p; p += 16;
        }
        if (*(int *)&a.flags & 64) {
            a.len1B4 = *(H2 *)p; p += 2;
            func_005A4724(a.str1B6, p, *(short *)&a.len1B4);
        }
        if (D_0064A300) D_0064A300(a0, a1, a2, &a);
        break;
    case 6:
        func_005A48D8(&b, 0, sizeof(PB));
        *(short *)&b.h0 = id;
        b.w2 = *(W4 *)p; p += 4;
        b.w8 = *(W4 *)p; p += 4;
        b.wc = *(W4 *)p; p += 4;
        b.d14 = *(B100 *)p; p += 100;
        if (D_0064A300) D_0064A300(a0, a1, a2, &b);
        break;
    }
    } while (0);
    return id;
}
