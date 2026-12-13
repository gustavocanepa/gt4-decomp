/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 2 of 176 instructions differ. Not part of the build. */
/* LAN battle: drains the ack queue under its interrupt lock, then packs the speed/state word and the
 * control x/y into a packet for func_00501B20. Remaining: in the loop body after the lock call the
 * constant-1 copy (li s1,1, shared by pop(1) and the e.id == 1 test) issues one slot before the sll;
 * the original issues the sll first. */
#include "types.h"

struct IntrSection { s32 depth; s32 enabled; };
extern "C" void func_00576100(IntrSection *s);
extern "C" void func_00576140(IntrSection *s);
struct IntrLock {
    IntrSection *const s;
    IntrLock(IntrSection *section) : s(section) { func_00576100(section); }
    ~IntrLock() { func_00576140(s); }
};

struct Event {
    s32 id;
    Event(s32 i) : id(i) {}
};

struct AckQueue;
extern "C" void func_005F3290(AckQueue *q, s32 n);
struct AckQueue {
    u32 write; u32 read; s32 count; Event entries[16]; s32 pad; IntrSection cs;
    Event &front() { return entries[read]; }
    void pop(s32 n) { func_005F3290(this, n); }
};

struct Net {
    char p0[0x1FC]; s32 closed;
    char p200[0x8800 - 0x200]; AckQueue acks;
};

inline s32 popEvent(IntrSection *cs, AckQueue *q, s32 n) {
    IntrLock lock(cs);
    Event tmp(q->front());
    q->pop(n);
    return tmp.id;
}

struct Status { u16 pad; u16 flags; };
struct Control { s32 *data; s32 buttons; char pad[16]; s32 x, z, y;
    s32 X() { return x; }
    s32 Y() { return y; } };
struct Packet {
    u32 flags; char input[0x20]; char clock[0xC];
    s32 buttons; u16 x, y; s32 z; u32 state;
};
struct VE { s16 delta, index; void (*fn)(void *); };
struct Item { char b[0x214]; };
struct Self {
    char p0[0x64]; char *vt;
    char p1[0xE444 - 0x68]; s32 player;
    char p2[0xE454 - 0xE448]; s32 local; s32 active;
    char p3[0xE480 - 0xE45C]; Net *net;
    char p4[0xE50C - 0xE484]; Item items[5];
    char p5[0xF184 - 0xE50C - 5 * 0x214]; char input[0x14]; char status[0xF2F4 - 0xF198]; Control control;
    char p6[0xF370 - 0xF2F4 - sizeof(Control)]; u32 flags;
};

extern "C" void func_005A48D8(void *, s32, s32);
extern "C" Status *func_0055F1F0(void *);
extern "C" s32 func_003378E0(Self *, s32);
extern "C" void *func_00335E68(void *) throw();
extern "C" void func_00426D50(void *, void *, void *);
extern "C" f32 func_0033D928(s32 *, s32 *);
extern "C" s32 func_004601A8(void);
extern "C" void func_001024A8(void *);
extern "C" s32 func_00501B20(Net *, Packet *);
extern "C" void func_00337260(Self *) throw();

static inline u32 packState() {
    s32 a, b;
    f32 speed = func_0033D928(&a, &b);
    u32 on = func_004601A8() != 0;
    u32 state = (u32)(speed * 100.0f) << 16 | (b & 1);
    state |= a << 1 | on << 15;
    return state;
}

extern "C" void func_00338088(Self *self, s32 arg) {
    if (!self->active) return;
    for (;;) {
        Net *net = self->net;
        IntrSection *cs = &net->acks.cs;
        AckQueue *acks = &net->acks;
        bool pending = false;
        if (!net->closed) pending = net->acks.count != 0;
        if (!pending) break;
        Event e(popEvent(cs, acks, 1));
        if (e.id == 1) {
            VE *v = (VE *)(self->vt + 0x280);
            v->fn((char *)self + v->delta);
        }
    }
    Packet packet;
    func_005A48D8(&packet, 0, sizeof(Packet));
    u32 low = func_0055F1F0(self->status)->flags & 3;
    Control *c = &self->control;
    if (!func_003378E0(self, arg)) {
        u32 f = self->flags;
        if ((f & 0x18) == 0x10 || (f & 0x18) == 0x18) self->flags = f & ~0x18;
        if (self->local) {
            low |= 4;
            func_00426D50(self->input, packet.input, func_00335E68(&self->items[self->player]));
        }
    }
    u32 state = packState();
    func_001024A8(packet.clock);
    packet.buttons = c->buttons;
    packet.x = c->X();
    packet.y = c->Y();
    packet.z = c->z;
    packet.state = state;
    packet.flags = low | self->flags;
    if (!func_00501B20(self->net, &packet)) func_00337260(self);
}
