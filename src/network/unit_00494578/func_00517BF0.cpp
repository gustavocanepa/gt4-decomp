#include "stream_record.h"
struct G {
    char pad[0x104];
    int m104;
};
extern G *D_00854150;
extern "C" StreamRecord *func_00515EE8(unsigned int) throw();
extern "C" int func_00518620(int *, unsigned int);
extern "C" int func_00538228(void *, const char *, unsigned int);
extern "C" int func_00538418(void *, int);
extern "C" void *func_005A4724(void *, const void *, unsigned);

extern "C" int func_00517BF0(unsigned int a0, int a1, int a2) {
    int sp0;
    int r = 0x17;
    sp0 = 0;
    if (a0 >= 0x200) {
        return r;
    }
    if (a1 == 0) {
        return r;
    }
    if (a2 <= 0) {
        return r;
    }
    r = func_00518620(&sp0, a0);
    if (r != 0) {
        return r;
    }
    if (sp0 < a2) {
        return 0x1F;
    }
    StreamRecord *p = func_00515EE8(a0);
    if (p == 0) {
        return 0x17;
    }
    G *g = D_00854150;
    if (g == 0) {
        return 8;
    }
    if ((unsigned)g->m104 != p->sender) {
        return 9;
    }
    ByteStream *s1 = &p->stream;
    if (func_00538228(s1, (const char *)a1, a2) != 0) {
        return 0x1F;
    }
    func_00538418(s1, 1);
    func_005A4724(p->base, p->stream.data, p->stream.capacity);
    return 0;
}
