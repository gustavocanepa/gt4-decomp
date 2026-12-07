// 8-neighbour erosion filter over a byte image (row stride = width rounded up to 16).
// Border pixels become 1; interior = src & ~(AND of the 8 neighbours).
void func_001C1910(unsigned char *dst, unsigned char *src, unsigned w, unsigned h) {
    unsigned stride = (w + 15) & ~15u;
    for (unsigned y = 0; y < h; y++) {
        unsigned char *d = dst;
        unsigned char *s = src;
        if (y == 0 || y == h - 1) {
            for (unsigned x = 0; x < w; x++)
                *d++ = 1;
        } else {
            for (unsigned x = 0; x < w; x++) {
                if (x == 0 || x == w - 1) {
                    *d = 1;
                } else {
                    unsigned char *dn = s + stride;
                    unsigned char *up = s - stride;
                    unsigned char nw = up[-1];
                    unsigned char nn = up[0];
                    unsigned char ne = up[1];
                    unsigned char ww = s[-1];
                    unsigned char ee = s[1];
                    unsigned char sw = dn[-1];
                    unsigned char ss = dn[0];
                    unsigned char se = dn[1];
                    // Operand order found by matching: this compiler regroups a long `&` chain into a
                    // balanced tree by position, and retail's pairs are (nw,sw) (ww,se) (ee,ne) (nn,ss).
                    unsigned char all = nw & se & ee & sw & ne & ww & ss & nn;
                    *d = s[0] & (all ^ 1);
                }
                d++;
                s++;
            }
        }
        dst += stride;
        src += stride;
    }
}
