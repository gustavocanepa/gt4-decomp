/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 7 of 117 instructions differ. Not part of the build. */
#include "spr.h"
typedef unsigned char u8;
struct Node { Node *next; int id; };
struct Chan { char a; volatile u8 flag; char pad[2]; Node *head; int sema; };
struct Sub { char pad[0x1C]; Chan chan[3]; };
struct Spr { char pad[0x50]; Sub sub; };
struct Spr2 { char pad[0x6C]; Chan chan[3]; };
struct Entry { char pad[0xd]; volatile u8 flag; };
struct Dma { volatile unsigned int control; };
extern Dma *D_00629DC8[];
extern "C" int func_005ADB90();
extern "C" int func_005ADBC0();
extern "C" void func_005ADBF0(int);
extern "C" int func_005B72A8();
extern "C" int func_005B72F8();
static inline Entry *get_flag(void *base, int n) {
 int offset = n * 12 + 0x60;
 return (Entry *)((char *)base + offset);
}
static inline volatile u8 *flagp(Sub *p, int ch) { return (volatile u8 *)(ch * 12 + (int)p + 0x1D); }
static inline void remove(Node **head, Node *node) {
    Node *prev = 0;
    Node *cur = *head;
    while (cur) {
        if (cur == node) {
            if (prev) prev->next = node->next;
            else *head = node->next;
            break;
        }
        prev = cur; cur = prev->next;
    }
}
static inline void remove2(Node **head, Node *node) {
    Node *prev = 0;
    for (Node *cur = *head; cur; cur = cur->next) {
        if (cur == node) {
            if (prev) prev->next = cur->next;
            else *head = cur->next;
            break;
        }
        prev = cur;
    }
}
extern "C" int func_004A0F68(int ch) {
    Spr *s = (Spr *)spr_base();
    Sub *p = &s->sub;
    Node local;
    int result = 0;
    int count = 0x78;
    if (!*flagp(p, ch)) return 0;
    int id = func_005ADB90();
    local.id = id;
    func_005B72A8();
    Node **head = (Node **)(ch * 12 + (int)s + 0x70);
    local.next = *head;
    *head = &local;
    func_005B72F8();
    while (*flagp(p, ch)) {
        if (--count < 0) {
            Dma *d = D_00629DC8[ch];
            get_flag(s, ch)->flag = 0;
            *(Node **)get_flag((char *)s + 0x10, ch) = 0;
            while (d->control & 0x100) d->control &= ~0x100;
            result = -1;
            break;
        }
        func_005ADBC0();
    }
    func_005B72A8();
    Node **h2 = (Node **)(ch * 12 + (int)p + 0x20);
    remove(h2, &local);
    func_005B72F8();
    func_005ADBF0(id);
    return result;
}
