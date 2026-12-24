/* compiler: ee-gcc2.96-no-strict-aliasing */
/* D313 correction: two = 2 is an accepted named constant; only count > one - 1 is rejected. Clean count 8 of 98:
 * work/r405/6068/ge_one.cpp (count >= one, one/two named constants). */
/* D309 ruling: count > one - 1 is a contrived compare and two a single-use constant; the natural
 * form (count >= one, no two) is 84 of 98: work/r406/clean_00336068_84.cpp. */
/* NOT MATCHING: 2 of 98 instructions differ. Not part of the build. */
/*
 * Connection state step: if the net object reports failure (f210) the status words are reset;
 * otherwise, the first time through (state == 0), decide readiness from the peer count: with f78
 * set, against a limit (1, or need/one depending on f7C and f54 < f5C); without it, ready if any
 * peer, else (as client) poll func_004EFB58 for up to 6000 ticks. state becomes 1 (2 for a ready
 * host) and is then decremented; func_0055EDD8 and func_004EFAA8 finish the step.
 *
 * What decides the shape:
 *  - one and two are variables: need = host ? one : two gives retail's daddu a1,t0 / movz a1,2
 *    (a constant 2 gives li 2 / movn), lim = (f54 < f5C) ? need : one gives daddu / movz t0;
 *  - fA4 read into a local before the f7C = 0 store (lw before the f80 test);
 *  - the wait loop is a for (;;) that reuses count (count = net->count; ok = count != 0;
 *    if (m->ok) break;), which keeps count in a0 and ok in v1.
 *
 * Left (2 rows): retail tests the no-f78 branch with 'sltu v0, a0(count), t0(one); bnel'. Written
 * count >= one, cse knows one == 1 and folds it to 'beql a0, zero' (8 rows off). Written
 * count > one - 1, as here, the compare stays a sltu and every other row lines up, but cse
 * turns it into 0 < count and reuses $v1 (state, known 0 here), so the operands and the branch
 * sense are swapped. Retail's cse did not see the constant in that block; goto/label forms,
 * one = (f210 == 0) or (net == n), count load placement, swapped arms (55) and other compare
 * spellings do not reach it.
 */
struct Net { char p0[0xA4]; unsigned fA4; char pA8[0x210 - 0xA8]; int f210; char p214[0x67E0 - 0x214]; unsigned count; };
struct Mgr { char p0[0x54]; unsigned f54; char p58[4]; unsigned f5C; Net *net; char p64[4]; int host; char p6C[4];
             unsigned ok; int state; int f78; unsigned f7C; unsigned f80; };
extern "C" long func_00578560(void);
extern "C" void func_00578B10(int);
extern "C" void func_004EFB58(Net *);
extern "C" void func_0055EDD8(Mgr *);
extern "C" void func_004EFAA8(Net *);
static inline int poll(Mgr *m) { func_004EFB58(m->net); return (m->ok = m->net->count != 0); }
extern "C" void func_00336068(Mgr *m) {
    Net *n = m->net;
    if (n->f210) { m->f80 = 0; m->f7C = 1; m->ok = 0; return; }
    int host = m->host;
    unsigned one = 1;
    unsigned two = 2;
    unsigned need = host ? one : two;
    if (m->state == 0) {
        unsigned count = n->count;
        if (m->f78) {
            unsigned lim = 1;
            if (m->f7C) lim = (m->f54 < m->f5C) ? need : one;
            if (count < lim) { m->f7C = one; m->f80 = 0; m->ok = 0; }
            else { unsigned a4 = n->fA4; m->f7C = 0; if (!m->f80) m->f80 = a4 >= 2; m->ok = one; }
        } else if (count > one - 1) { m->ok = one; m->f80 = count >= 2; }
        else {
            m->ok = 0;
            m->f80 = 0;
            if (!m->host) {
                long t = func_00578560();
                for (;;) {
                    func_004EFB58(m->net);
                    count = m->net->count;
                    m->ok = count != 0;
                    if (m->ok) break;
                    if (func_00578560() - t >= 6000) break;
                    func_00578B10(1000);
                }
            }
        }
        m->state = 1;
        if (m->host && m->ok) m->state = 2;
    }
    m->state--;
    func_0055EDD8(m);
    func_004EFAA8(m->net);
}
