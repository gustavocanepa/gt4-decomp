#ifndef GT4_ACK_QUEUE_H
#define GT4_ACK_QUEUE_H

#include "types.h"

/* Queue of one-word messages at +0x8800 of the network input-sync object, shared by the sync
 * thread (func_005024B0), which moves messages between it and the peers, and the LAN battle
 * (func_00338088), which reads them. func_00501BF0 adds one. All names are inferred. */

/* Interrupt-safe section: func_00576100 enters it, func_00576140 leaves it. */
struct IntrSection { s32 depth; s32 enabled; };
extern "C" void func_00576100(IntrSection *s);
extern "C" void func_00576140(IntrSection *s);
struct IntrLock {
    IntrSection *const s;
    IntrLock(IntrSection *section) : s(section) { func_00576100(section); }
    ~IntrLock() { func_00576140(s); }
};

struct Ack {
    s32 id;     /* 1 ends the race; no other value is known */
    Ack(s32 i) : id(i) {}
};

struct AckQueue;
extern "C" void func_0060F3A0(AckQueue *q, s32 n);  /* count += n, write += n (mod 16) */
extern "C" void func_005F3290(AckQueue *q, s32 n);  /* count -= n, read += n (mod 16) */
struct AckQueue {
    u32 write; u32 read; s32 count; Ack entries[16]; s32 pad; IntrSection cs;
    s32 capacity() { return 16; }
    s32 space() { return capacity() - count; }
    Ack &front() { return entries[read]; }
    void commit(const s32 &n) { IntrLock intr(&cs); func_0060F3A0(this, n); }
    void discard(s32 n) { if (n > 0) func_005F3290(this, n); }     /* the caller holds the lock */
    void pop(s32 n) { IntrLock intr(&cs); discard(n); }
    s32 take() { IntrLock intr(&cs); Ack ack(front()); discard(1); return ack.id; }
};

typedef char AckQueueSizeCheck[sizeof(AckQueue) == 0x58 ? 1 : -1];

#endif
