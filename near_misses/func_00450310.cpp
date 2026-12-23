/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 21 of 97 instructions differ. Not part of the build.
 * Rebases a loaded blob in place: every non-null pointer field (and the pointers in its three
 * tables) gets the distance between the blob's new address and the address stored in `self`.
 * Left: retail never schedules a later field load above the preceding field store (self before
 * p8, each table pointer before its count, and the last loop's index increment after the call);
 * ours lets sched1 hoist the loads, since the fields are disjoint offsets from the same base. */
struct Entry { int a, b; char *p8, *pC; };
struct Blob {
    int p0;
    Blob *self;
    char *p8;
    int pC;
    unsigned short n10, n12, n14, n16;
    char **p18;
    char *p1c;
    char *p20;
    Entry *p24;
    char **p28;
};
extern "C" {
void func_00498B28(void *);
void func_00498AE0(void *);
}
extern "C" void func_00450310(Blob *p) {
    if (p) {
        int delta = (char *)p - (char *)p->self;
        p->self = p;
        if (p->p8) p->p8 += delta;
        if (p->p18) {
            p->p18 = (char **)((char *)p->p18 + delta);
            for (int i = 0; i < p->n10; i++)
                if (p->p18[i]) p->p18[i] += delta;
        }
        if (p->p1c) {
            p->p1c += delta;
            func_00498B28(p->p1c);
        }
        if (p->p20) p->p20 += delta;
        if (p->p24) {
            p->p24 = (Entry *)((char *)p->p24 + delta);
            for (int i = 0; i < p->n14; i++) {
                if (p->p24[i].p8) p->p24[i].p8 += delta;
                if (p->p24[i].pC) p->p24[i].pC += delta;
            }
        }
        if (p->p28) {
            p->p28 = (char **)((char *)p->p28 + delta);
            for (int i = 0; i < p->n16; i++) {
                if (p->p28[i]) {
                    p->p28[i] += delta;
                    func_00498AE0(p->p28[i]);
                }
            }
        }
    }
}
