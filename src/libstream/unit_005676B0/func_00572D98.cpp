/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Builds a Huffman decoding table for the inflater (inferred): Info-ZIP's huft_build from
   Mark Adler's public-domain inflate.c, with the tables carved out of the stream's table
   arena (st->next) instead of malloc and without the over-subscription checks.
   b[0..n-1] are the code lengths, codes below s are literal values, the others take their
   base value from d and their extra bits from e. *t receives the first-level table and *m
   (set to `bits` on entry) the number of bits it decodes. Returns nonzero when the code is
   incomplete and uses more than one length. */
typedef unsigned char u8;
typedef unsigned short u16;

/* A table entry: e > 16 links a sub-table of e - 16 bits, e == 16 is a literal, e == 15
   ends the block, 99 marks an invalid code, other values count extra bits. */
struct Huft {
    Huft *next;
    u16 n;
    u8 b;
    u8 e;
};

struct InflateStream {
    char pad00[0x2C];
    Huft *next; /* 0x2C: next free entry of the table arena */
};

#define BMAX 16   /* maximum code length */
#define N_MAX 288 /* maximum number of codes */

extern "C" int func_00572D98(InflateStream *st, unsigned *b, unsigned n, unsigned s, u16 *d,
                             u16 *e, Huft **t, int *m, int bits) throw() {
    unsigned c[BMAX + 1]; /* number of codes of each length */
    unsigned x[BMAX + 1]; /* first value index of each length */
    unsigned v[N_MAX];    /* values in order of code length */
    Huft *u[BMAX];        /* table stack */
    Huft r;               /* entry being built */
    Huft **link = t;      /* where the next table is chained */
    unsigned a;           /* codes of length k left */
    unsigned f;           /* repeat count of the current entry */
    unsigned g;           /* maximum code length */
    int h;                /* table level */
    unsigned i;           /* Huffman code, bit-reversed */
    unsigned j;
    unsigned k;           /* minimum code length */
    int len;
    unsigned sum;
    unsigned l;           /* bits per table */
    unsigned *p;
    unsigned *vp;         /* next value */
    Huft *q;              /* current table */
    int w;                /* bits decoded before the current table */
    unsigned *xp;
    unsigned *cp;
    unsigned *cq;
    unsigned *tp;
    unsigned z;           /* entries in the current table */
    unsigned val;
    unsigned bl;          /* code length being placed */

    *m = bits;

    /* Count the codes of each length. */
    p = c - 1;
    unsigned *end = c + BMAX;
    do
        *++p = 0;
    while (p != end);
    end = b + n;
    p = b;
    do {
        c[*p]++;
        p++;
    } while (p != end);
    if (c[0] == n) {
        *t = 0;
        *m = 0;
        return 0;
    }

    /* Bound the lookup bits by the shortest and longest lengths. */
    l = *m;
    for (len = 1; len <= BMAX; len++)
        if (c[len])
            break;
    k = len;
    if (l < k)
        l = k;
    for (len = BMAX; len; len--)
        if (c[len])
            break;
    g = len;
    if (l > (unsigned)len)
        l = len;
    *m = l;

    /* Count the unused codes; the last length absorbs them. */
    int y = 1 << k;
    for (cp = c + k; cp != c + len; cp++, y <<= 1)
        y -= *cp;
    y -= *cp;
    *cp += y;

    /* Starting offsets into v for each length. */
    x[0] = 0;
    tp = x + 2;
    x[1] = sum = 0;
    unsigned *cend = c + len;
    for (cq = c + 1; cq != cend; )
        *tp++ = (sum += *cq++);

    /* Sort the values by code length. */
    unsigned *bend = b + n;
    for (val = 0; b != bend; val++) {
        unsigned nb = *b++;
        if (nb != 0)
            v[x[nb]++] = val;
    }

    /* Generate the codes and fill the tables. */
    h = -1;
    x[0] = i = 0;
    vp = v;
    u[0] = 0;
    q = 0;
    w = -l;
    z = 0;

    for (bl = k; bl <= g; bl++) {
        a = c[bl];
        while (a--) {
            /* Open the tables this code needs. */
            while (bl > w + l) {
                h++;
                w += l;

                z = (z = g - w) > l ? l : z;
                if ((f = 1 << (j = bl - w)) > a + 1) {
                    f -= a + 1;
                    xp = c + bl;
                    while (++j < z) {
                        if ((f <<= 1) <= *++xp)
                            break;
                        f -= *xp;
                    }
                }
                z = 1 << j;

                q = st->next;
                st->next = q + z + 1;
                *link = q + 1;
                *(link = &q->next) = 0;
                u[h] = ++q;

                if (h) {
                    x[h] = i;
                    r.b = (u8)l;
                    r.e = (u8)(16 + j);
                    r.n = 0;
                    r.next = q;
                    j = i >> (w - l);
                    u[h - 1][j] = r;
                }
            }

            r.b = (u8)(bl - w);
            if (vp >= v + n)
                r.e = 99;
            else if (*vp < s) {
                r.e = (u8)(*vp < 256 ? 16 : 15);
                r.n = (u16)*vp;
                vp++;
            } else {
                r.e = (u8)e[*vp - s];
                r.n = d[*vp++ - s];
            }

            /* Replicate the entry over the table. */
            f = 1 << (bl - w);
            for (j = i >> w; j < z; j += f)
                q[j] = r;

            /* Advance the bit-reversed code. */
            for (j = 1 << (bl - 1); i & j; j >>= 1)
                i ^= j;
            i ^= j;

            /* Close the tables this code finished. */
            while ((i & ((1 << w) - 1)) != x[h]) {
                h--;
                w -= l;
            }
        }
    }

    return y != 0 && g != 1;
}
