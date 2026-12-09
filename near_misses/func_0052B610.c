/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 2 of 35 instructions differ. Not part of the build. */
/*
 * Receive loop: calls the receive callback D_0064B4B0->recv(c->handle, &key, &len, c->x4C,
 * 0x5AA, &count) with count zeroed before each call; on success a zero count ends the loop,
 * two or more go to func_0052B6A0(c, key, len, count) (key is an 8-byte Id passed in a1), and
 * the loop runs while count != 0 (a failed call also goes to that test). Returns 0.
 *
 * What decides the shape: C with -fno-strict-aliasing; count unsigned (sltiu); count also
 * zeroed at its declaration (the extra sw in the prologue); the callback pointer read into a
 * local before 'count = 0' inside the loop (the back edge then reloads D_0064B4B0 in its delay
 * slot); do { } while (count != 0) with the recv test wrapping the two count tests.
 *
 * What is left: retail issues the loop-head 'sw zero, 0x14(sp)' in the second cycle (after the
 * D_0064B4B0 load, before the recv-pointer load) and the c->handle load later; here the store
 * comes after the recv-pointer load (it is a write-after-read on that may-alias load), so the
 * handle load moves up. Storing first (count = 0 before the callback read) frees the store but
 * the scheduler then issues it before the D_0064B4B0 load (6 rows). Statement orders with
 * handle/x4C locals (54 forms), nosched1/nogcse/as2004/-g profiles, int/void* parameters and a
 * stack struct for key/len/count did not change it.
 */
typedef struct Id { int a, b; } Id;
typedef struct Api { char pad[0x34]; int (*recv)(int, Id *, int *, int, int, unsigned int *); } Api;
typedef struct Conn { int handle; char pad[0x48]; int x4C; } Conn;
extern Api *D_0064B4B0;
extern void func_0052B6A0(Conn *, Id, int, unsigned int);
int func_0052B610(Conn *c)
{
    int (*f)(int, Id *, int *, int, int, unsigned int *);
    Id key;
    int len;
    unsigned int count = 0;
    do {
        f = D_0064B4B0->recv;
        count = 0;
        if (f(c->handle, &key, &len, c->x4C, 0x5AA, &count) == 0) {
            if (count == 0) break;
            if (count >= 2) func_0052B6A0(c, key, len, count);
        }
    } while (count != 0);
    return 0;
}
