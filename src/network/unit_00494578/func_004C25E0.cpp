/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_candidate.h"
extern "C" int func_004C9580(unsigned *, int);
extern "C" short func_004C3680(ConversionContext *, unsigned char, int);

extern "C" int func_004C25E0(ConversionContext *arg0, Run **arg1, int arg2, int arg3, WordRecord *s1, WordRecord *s5,
                             WordRecord *base, unsigned *ctx, unsigned char s9, int s10) {
    int cnt = 0;
    Entry *o = (Entry *)func_004C8C20(arg0, arg2 * 0x10);
    if (o == 0) return 0x80000320;
    Run *h = (Run *)func_004C8C20(arg0, 0x10);
    if (h == 0) {
        func_004C8C38(arg0, o);
        return 0x80000320;
    }
    h->length = arg3;
    h->count = arg2;
    h->data = o;
    h->next = *arg1;
    *arg1 = h;
    if (s5 >= s1) {
        do {
            if (func_004C9580(ctx, ((s1->bytes[4] & 0x3F) << 3) | (s1->bytes[5] >> 5)) == 1) {
                int v = s10 + (unsigned int)((char *)s1 - (char *)base) / 6;
                o->payload.word.word = s1;
                cnt++;
                o->flags = v;
                short r = func_004C3680(arg0, s9, v);
                o->payload.word.font = s9;
                o->payload.word.adjustment = r;
                o->payload.word.unknownB = 0;
                o++;
            }
            s1++;
        } while (s5 >= s1);
    }
    return cnt;
}
