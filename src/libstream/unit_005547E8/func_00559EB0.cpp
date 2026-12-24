/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Per-slot voice service (func_0055A430 calls it for 48 slots): in state 3, applies the slot volume/
   key/parameters and loop flag to its voice through Voice setters; if the slot has no voice yet, one
   is found with a VoiceFilter scan and initialised from the slot headers first. */
#include "libstream/voice_filter.h"
typedef unsigned char u8;
typedef unsigned short u16;
struct Table;
struct Hdr {
    char pad0[1];
    u8 b1;
    u8 b2;
    signed char b3;
    u8 flags;
    u8 b5;
    char pad6[2];
    u16 h8, hA;
    u8 bC, bD, bE, bF;
};
struct Slot;
struct Voice {
    char pad0[0x10];
    Slot *owner;
    char pad14[0x1F - 0x14];
    u8 dirty, envDirty;
    char pad21[0x25 - 0x21];
    u8 b25;
    char pad26[0x2A - 0x26];
    u8 pitchDirty;
    char pad2B;
    u8 b2C, b2D, b2E;
    char pad2F;
    int f30, f34;
    Table *table;
    int f3C;
    char pad40[0x54 - 0x40];
    int f54;
    char pad58[0x64 - 0x58];
    short volL, volR;
    int f68;
    char pad6C[4];
    int f70, f74, f78, f7C, f80, f84;
    char pad88[4];
    int f8C;
    char pad90[2];
    u16 h92, h94;

    void setVolume(int l, int r) { volL = l; volR = r; dirty = 1; }
    void setF74(int x) { f74 = x; b2C = 1; }
    void setF68(int x) { f68 = x; dirty = 1; }
    void setF54(int x) { f54 = x; dirty = 1; }
    void setF70(int x) { f70 = x; dirty = 1; }
    void setEnv(int a, int b, int c) { f78 = a; f7C = b; f80 = c; envDirty = 1; }
    void setF84(int x) { f84 = x; envDirty = 1; }
    void setPitch(int x) { f8C = x; pitchDirty = 1; }
    void setH92(int x) { h92 = x; b2D = 1; }
    void setB25(int on) { b25 = on; }
    void setH94(int x) { h94 = x; b2E = 1; }
};
struct Slot {
    Voice *voice;
    Table *table;
    Hdr *t1;
    Hdr *t2;
    int pad10;
    int state;
    int f18;
    int volL, volR;
    int key;
    int f28;
    int f2C;
    int f30;

    void update();
};
extern "C" {
extern unsigned long long D_006C8BD0;
Voice *func_0055D0B0(VoiceFilter *filter, int key);
int func_005599D0(void *, void *);
void *func_00559A88(void *, int);
void func_0055D630(Voice *, int);
void func_0055D5F0(Voice *, int);
void func_0055D680(void *, void *);
void func_0055D6D0(Voice *);
}

inline void Slot::update() {
    voice->setVolume(volL, volR);
    voice->f34 = key;
    voice->setF74(f28);
    voice->setF68(f2C);
    if (t2->flags != 0 && f30 == 0)
        voice->setB25(1);
    else
        voice->setB25(0);
}

extern "C" void func_00559EB0(Slot *s) {
    if (s->state != 3)
        return;
    if (s->voice != 0) {
        s->update();
        return;
    }
    if (s->t1 == 0 || s->t2 == 0)
        return;
    VoiceFilter filter(D_006C8BD0);
    s->voice = func_0055D0B0(&filter, s->key);
    if (s->voice == 0)
        return;
    s->voice->owner = s;
    s->voice->f3C = s->f18;
    s->voice->f30 = 5;
    s->voice->f34 = s->key;
    if (s->t2->flags & 0x80)
        s->voice->setB25(1);
    if (s->t2->flags & 0x20) {
        func_0055D630(s->voice, 10);
        func_0055D5F0(s->voice, 0x7F);
    }
    s->voice->table = s->table;
    s->voice->setEnv(s->t2->b2 * 16, 0x3C0, s->t2->b3);
    s->voice->setPitch(func_005599D0(s->table, s->t2));
    s->voice->setH92(s->t2->h8);
    s->voice->setH94(s->t2->hA);
    int a;
    if (!(s->t2->flags & 0x40))
        a = s->t2->bF;
    else
        a = s->t1->b5;
    if (a != 0x7F) {
        void *p = func_00559A88(s->table, a);
        if (p != 0)
            func_0055D680(s->voice, p);
    }
    if (s->t2->flags & 0x10)
        s->voice->setF84(s->t1->flags);
    else
        s->voice->setF84(s->t2->bE);
    s->voice->setF54(s->t1->b1 * s->t2->bC);
    s->voice->setF70(s->t2->bD);
    func_0055D6D0(s->voice);
    s->update();
}
