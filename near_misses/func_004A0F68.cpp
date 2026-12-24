/* compiler: ee-gcc2.96-nogcse */
/* NOT MATCHING: 55 of 117 instructions differ (ee-gcc2.96-nogcse). Not part of the build.
 * D324 (ruling): clean form at 55: the channel fields are the declared Chan fields reached through
 * the two struct views retail's base registers imply (Spr2 for s: chan[ch].head / .flag at s + 0x70 /
 * 0x6D; Sub p: chan[ch].flag / .head at p + 0x1D / 0x20); this replaces the raw get_flag/Entry offset
 * helper (work/r420/cand_004A0F68_55_typed.cpp). One base p->chan[ch] everywhere is 114 and a
 * consistent Chan *c form 116-117 (work/r407/0f68/), both rejected as worse.
 * D177 (ruled D178): 56 -> 55: count = 0x78 after the callback id init; the second func_005B72A8
 * after the h2/prev local inits (still before the *h2 read); the removal written if (!prev) ... else.
 * D131: count = 0x78 declared after the early return (named constant after the guard): 58 -> 56.
 * D115: clean form. Only the DMA control register (MMIO) is volatile; the channel and entry flags are
 * plain RAM. The list removal is written in the function body (compares against &local directly, as
 * retail does with beq $a1, $sp) instead of through an inline remove(head, node): 78 -> 58.
 * Left: retail polls the flag through a pointer held in $s0 (lbu 0($s0)), keeps the callback id in a
 * stack slot (0x14) rather than $fp, and rotates the s-registers differently (oracle: forcing 11
 * pseudos leaves 32; 9 instructions cannot be aligned). The earlier volatile-flag draft (7 as
 * written) is in git history; the rules do not accept volatile on RAM flags. */
#include "spr.h"
typedef unsigned char u8;
struct Node { Node *next; int id; };
struct Chan { char a; u8 flag; char pad[2]; Node *head; int sema; };
struct Sub { char pad[0x1C]; Chan chan[3]; };
struct Spr { char pad[0x50]; Sub sub; };
struct Spr2 { char pad[0x6C]; Chan chan[3]; };
struct Dma { volatile unsigned int control; };
extern Dma *D_00629DC8[];
extern "C" int func_005ADB90();
extern "C" int func_005ADBC0();
extern "C" void func_005ADBF0(int);
extern "C" int func_005B72A8();
extern "C" int func_005B72F8();
static inline u8 *flagp(Sub *p, int ch) { return &p->chan[ch].flag; }
extern "C" int func_004A0F68(int ch) {
    Spr *s = (Spr *)spr_base();
    Sub *p = &s->sub;
    Node local;
    int result = 0;
    if (!*flagp(p, ch)) return 0;
    int id = func_005ADB90();
    local.id = id;
    int count = 0x78;
    func_005B72A8();
    Node **head = &((Spr2 *)s)->chan[ch].head;
    local.next = *head;
    *head = &local;
    func_005B72F8();
    while (*flagp(p, ch)) {
        if (--count < 0) {
            Dma *d = D_00629DC8[ch];
            ((Spr2 *)s)->chan[ch].flag = 0;
            ((Spr2 *)s)->chan[ch].head = 0;
            while (d->control & 0x100) d->control &= ~0x100;
            result = -1;
            break;
        }
        func_005ADBC0();
    }
    Node **h2 = &p->chan[ch].head;
    Node *prev = 0;
    func_005B72A8();
    Node *cur = *h2;
    while (cur) {
        if (cur == &local) {
            if (!prev) *h2 = local.next;
            else prev->next = local.next;
            break;
        }
        prev = cur; cur = prev->next;
    }
    func_005B72F8();
    func_005ADBF0(id);
    return result;
}
