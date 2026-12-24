/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 8 of 122 instructions differ. Not part of the build. */
/* D359 (prototype sweep): func_00447598 returns signed char, as its matched definition declares; equal count. */
/* D197: the clean form (the do { } while (0) as a plain statement, work/r183/w0/0011A2D8_st.cpp)
 * is 89 of 122 under the default profile (no marker), 94 under ee-gcc2.96-no-strict-aliasing. */
/* D87: the do { } while (0) wrapper(s) here change the code: as a plain block, plain statements or an
 * inline function the draft is 94 of 122 (the rules count that figure). */
/* The do { } while (0) around it = it->next is a sched1 barrier device, not known original source.
   Left: gcse PRE moves the loop-bottom load of fp->p60 to the end of the if body (retail keeps it in
   the bottom block), which also changes two reload registers. */
typedef int s32;
typedef unsigned char u8;

struct VEntry { short delta; short index; s32 (*fn)(void *, s32); };
struct Item { char pad0[0x10]; Item *next; s32 f14; char pad18[8]; char name[1]; };
struct List { s32 count; char pad4[4]; Item **p8; char padC[8]; Item *head; };
struct Fp { char pad[0x60]; List *p60; char pad64[0xC]; void *p70; };
struct A2 { char pad[0x6C]; Fp *p6C; };
struct Obj { char pad[0x12C]; char *vt; };
struct Self { char pad0[4]; char names[6][0x80]; char f304[6][0x10]; s32 f364[6]; s32 f37C[6]; char pad394[0x10C]; s32 f4A0; };

extern "C" void RaceEntryBase__sortByRank(void *);
extern "C" char *func_00445450(char *);
extern "C" s32 func_00445AE8(void *, void *);
extern "C" signed char func_00447598(void *, s32);
extern "C" char *func_005A609C(char *, const char *);

extern "C" void func_0011A2D8(Self *self, Obj *arg1, A2 *arg2) {
    Fp *fp = arg2->p6C;
    s32 i = 0;
    s32 n = 0;
    Item *it;
    RaceEntryBase__sortByRank(fp->p60);
    it = fp->p60->head;
    for (; i < fp->p60->count; i++) {
        if (it->f14 != 0) {
            char *nm = it->name;
            func_005A609C(self->names[n], func_00445450(nm));
            func_00445AE8(nm, self->f304[n]);
            self->f37C[n] = func_00447598(fp->p70, n);
            VEntry *e = (VEntry *)(arg1->vt + 0x60);
            self->f364[n] = e->fn((char *)arg1 + e->delta, it->f14);
            n++;
        }
        do { it = it->next; } while (0);
    }
    n = fp->p60->count - 1;
    it = fp->p60->p8[0];
    self->f4A0 = n;
    {
        char *nm = it->name;
        func_005A609C(self->names[n], func_00445450(nm));
        func_00445AE8(nm, self->f304[n]);
        self->f37C[n] = 0;
        VEntry *e = (VEntry *)(arg1->vt + 0x60);
        self->f364[n] = e->fn((char *)arg1 + e->delta, it->f14);
    }
}
