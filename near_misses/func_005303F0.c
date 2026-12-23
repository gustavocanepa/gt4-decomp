/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 11 of 99 instructions differ (10 once aligned). Not part of the build.
 * D62 (from an oracle climb, made natural): the pair is cleared just before the func_00532D98()
 * call (12 when cleared after the resolve call, 17-93 elsewhere); buf set after that call, the
 * settings stored straight from the request in field order (x8, x4, x14, x18), resolve's x18/x4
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
struct Req { int kind; int x4; int x8; int len; void *data; int x14; int x18; };
typedef struct Settings Settings;
struct Settings { int x8; int x4; int x14; int x18; };
typedef struct Api Api;
struct Api {
    char pad[0x44];
    int (*resolve)(Id *out, Api *api, int x18, int x4);
    char pad48[0x70 - 0x48];
    int (*isNull)(Id id);
};
extern Settings D_0064B488;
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
    Api *api;
    unsigned char *buf, *p;
    unsigned short total;
    if (r->x14 == 0)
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
    D_0064B488.x8 = r->x8;
    buf = D_00868190;
    D_0064B488.x4 = r->x4;
    D_0064B488.x14 = r->x14;
    D_0064B488.x18 = r->x18;
    api = D_0064B4B0;
    e = func_00535780(api->resolve(&key, api, D_0064B488.x18, D_0064B488.x4));
    if (e != 0)
        return e;
    if (D_0064B4B0->isNull(key))
        return 0x23;
    func_00538F70(buf + 2, 0x8001);
    func_00538F70(buf + 4, 8);
    p = buf + 0xE;
    pair.a = r->x4;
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
