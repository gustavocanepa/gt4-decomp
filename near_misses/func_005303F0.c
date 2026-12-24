/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 11 of 99 instructions differ. Not part of the build.
 * D358 (ruling): D_0064B488 typed as the matched func_00530B00 declares it, Hook { flags, id,
 * void (*call)(Output *), data }, with the request's callback as a pointer and named fields (the
 * x8/x4/x14/x18 names below are the old ones: flags, id, call, data). Equal 11.
 * D191 (ruling): cleaner equal form: D_0064B4B0 read directly in the resolve call (no api
 * local) and buf set after the four settings stores (it sat between x8 and x4). 11 either way.
 * D62 (from an oracle climb, made natural): the pair is cleared just before the func_00532D98()
 * call (12 when cleared after the resolve call, 17-93 elsewhere); the settings stored straight
 * from the request in field order (x8, x4, x14, x18), then buf; resolve's x18/x4
 * read back from D_0064B488. Left: ours fills the func_00532D98 delay slot with the pair clear
 * (retail: nop, sd $zero after the first settings store); retail loads the Api pointer into $a1
 * with &key in the jalr delay slot, ours loads it into $t0, copies it to $a1 in the slot and
 * issues &key (addiu $a0,$sp,0x10) first; the settings loads/stores interleave differently. */
/* Sends a typed data message (type 0x19) to the peer named in the request: validates it, stores
 * the request settings, resolves the peer Id, then builds the packet {len, 0x8001, 8, Pair,
 * [0x8002, len, data]} in the shared send buffer. */
typedef struct Id Id;
struct Id { unsigned int lo, hi; };
typedef struct Pair Pair;
struct Pair { int a, b; };
typedef struct Req Req;
struct Output;
struct Req { int kind; int id; int flags; int len; void *data; void (*call)(struct Output *); int x18; };
typedef struct Hook Hook;
struct Hook { int flags, id; void (*call)(struct Output *); int data; };
typedef struct Api Api;
struct Api {
    char pad[0x44];
    int (*resolve)(Id *out, Api *api, int x18, int x4);
    char pad48[0x70 - 0x48];
    int (*isNull)(Id id);
};
extern Hook D_0064B488;
extern Api *D_0064B4B0;
extern unsigned char D_00868190[];
extern int func_00532D98();
extern int func_00535780(unsigned int r);
extern int func_00538F70(unsigned char *p, unsigned int v);
extern void *func_005A4724(void *dst, const void *src, unsigned int n);
extern int func_00531F40(int c, Id id, unsigned int type, unsigned int sub, int len, void *data);

int func_005303F0(Req *r) {
    Pair pair;
    Id key;
    int e;
    int kind;
    unsigned char *buf, *p;
    unsigned short total;
    if (r->call == 0)
        return 0x17;
    kind = r->kind;
    if (kind != 1)
        return 0x26;
    if (r->len >= 0x12D)
        return 0x17;
    *(long long *)&pair = 0;
    e = func_00532D98();
    if (e != 0)
        return e;
    D_0064B488.flags = r->flags;
    D_0064B488.id = r->id;
    D_0064B488.call = r->call;
    D_0064B488.data = r->x18;
    buf = D_00868190;
    e = func_00535780(D_0064B4B0->resolve(&key, D_0064B4B0, D_0064B488.data, D_0064B488.id));
    if (e != 0)
        return e;
    if (D_0064B4B0->isNull(key))
        return 0x23;
    func_00538F70(buf + 2, 0x8001);
    func_00538F70(buf + 4, 8);
    p = buf + 0xE;
    pair.a = r->id;
    pair.b = kind;
    *(Pair *)(buf + 6) = pair;
    if (r->len > 0) {
        func_00538F70(p, 0x8002);
        func_00538F70(buf + 0x10, (unsigned short)r->len);
        p = buf + 0x12;
        func_005A4724(p, r->data, r->len);
        p += r->len;
    }
    total = p - buf;
    *(unsigned short *)buf = total;
    return func_00531F40(0, key, 0, 0x19, total, buf);
}
