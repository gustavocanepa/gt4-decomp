#include "datagram_socket.h"

/* What a queued message holds: when it was sent, its flags and the record. */
struct Entry { char pad0[0xC]; unsigned short flags; short pad2; char sub[1]; };
struct Node { int f0; Node *next; Entry e; };
extern "C" void func_00538F98(unsigned short *, unsigned short *);
extern "C" int func_0052CEA0(DatagramPeer *, unsigned short);
extern "C" Node *func_0052DD60(MessageQueue *);
extern "C" unsigned short func_00528770(char *);
extern "C" int func_0052D8B0(MessageQueue *, Node *);

extern "C" int func_0052C4A8(DatagramPeer *peer, unsigned short *acks, unsigned int size, unsigned short *used) {
    unsigned short sp[2];
    int r = 0;
    if (peer == 0) return 0xD2F3;
    func_00538F98(acks, &sp[0]);
    acks++;
    int sz = sp[0] * 2 + 2;
    *used = sz;
    if (size < (unsigned short)sz) return 0xD2F5;
    unsigned int k = 0;
    if (sp[0] != 0) {
        MessageQueue *lst = &peer->sendQueue;
        do {
            unsigned short *cur = acks;
            acks++;
            func_00538F98(cur, &sp[1]);
            r = func_0052CEA0(peer, sp[1]);
            Node *n = func_0052DD60(lst);
            while (n != 0) {
                if (n->f0 != 0) {
                    Entry *e = n ? &n->e : 0;
                    char *p = n ? n->e.sub : (char *)0x10;
                    if (p != 0) {
                        if (func_00528770(p) == sp[1]) {
                            int v = func_0052D8B0(lst, n);
                            if (v != 0) r = v;
                            unsigned short fl = e->flags;
                            if (fl & 0x800) {
                                if (fl & 0x8000) peer->state = 0xC;
                                if (fl & 0x2000) peer->state = 5;
                            }
                            return r;
                        }
                    }
                }
                n = n->next;
            }
            k++;
        } while (k < sp[0]);
    }
    return r;
}
