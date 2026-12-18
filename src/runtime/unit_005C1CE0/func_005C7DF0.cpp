#include "types.h"

/* 8-byte element: the first word is copied by mCarGarageHandle__copyRetained, the float at +4 is read directly. */
struct Node {
    s32 h;
    float v;
};

/* Temporary at sp+0x10: its float lands at sp+0x14. */
struct Tmp {
    s32 h;
    float v;
};

/* 0x20-byte frame: tag byte at sp+0, temporary at sp+0x10, padding to the saves at sp+0x20. */
struct Frame {
    u8 tag;
    u8 pad0[0xF];
    Tmp t;
    s32 pad1[2];
};

extern "C" void mCarGarageHandle__copyRetained(Tmp *dst, Node *src);
extern "C" void func_005C8E20(Node *arg0, Tmp *arg1, u8 arg2);

extern "C" void func_005C7DF0(Node *first, Node *last, s32 unused, u8 tag) {
    Frame f;
    Node *p = first;

    f.tag = tag;
    if (p != last) {
        Tmp *pt = &f.t;
        do {
            mCarGarageHandle__copyRetained(pt, p);
            float v = p->v;
            Node *cur = p;
            p++;
            f.t.v = v;
            func_005C8E20(cur, pt, f.tag);
        } while (p != last);
    }
}
