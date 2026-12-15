/* NOT MATCHING: 7 of 341 instructions differ (0 op-rows). Not part of the build. */
/* The service table is read as D_0064B4A8[0]: an array element has a real alias set, so after reload the
 * create-pointer load depends only on the conn+0x128 store (its $v1), and notify is copied before
 * notifyArg: all five callback/pointer registers now match retail. Left: retail issues notifyArg's load
 * and store before notify's and B0/ptr before fAC; ours keeps notify first because sched1 issues the
 * notify load first (the only order that gives notify $v0 in local-alloc), and sched2 ties both on
 * priority and dependents, so the luid from sched1 decides. */
typedef unsigned short u16;
typedef enum StE { ST0, ST1, ST2, ST3 } StE;
typedef enum XE { X0 } XE;
struct Event;
typedef void (*EventCb)(struct Event *);
typedef int (*DataCb)(void *, int);
typedef void *T_ARG;
typedef EventCb T_AC;
typedef DataCb T_B4;
typedef DataCb T_BC;
typedef enum DestKind { DK_0, DK_1 } T_D0;
typedef int T_134;
typedef StE T_ST;
typedef StE T_100;


typedef struct Event {
    int f0;
    int f4;
    int f8;
    int fC;
    void *f10;
} Event;

typedef enum DestType { DT_0, DT_1, DT_2, DT_3, DT_4 } DestType;
typedef struct Conn {
    char pad0[0x100];
    T_100 f100;
    int f104;
    char pad108[0x1C];
    EventCb notify;
    T_ARG notifyArg;
    T_AC f12C;
    T_ARG f130;
    T_B4 f134;
    T_ARG f138;
    T_BC f13C;
    T_ARG f140;
    T_ST state;
    int f148;
    int pad14C;
    int f150;
    T_134 f154;
    T_D0 f158;
    int f15C;
    int sock;
} Conn;

typedef struct Params {
    int mode;
    char addr[8];
    int port;
    int f10;
    int f14;
    void *f18;
    int timeout;
    int f20;
    int f24;
    int f28;
    char *data;
    int len;
    Conn *conn;
    void *cb38;
    void *cb3C;
    void *cb40;
    void *cb44;
    void *cb48;
    int pad4C;
} Params;

typedef struct Ctx {
    int f0;
    int f4;
    char pad8[0x9C];
    EventCb notify;
    T_ARG notifyArg;
    T_AC fAC;
    T_ARG fB0;
    T_B4 fB4;
    T_ARG fB8;
    T_BC fBC;
    T_ARG fC0;
    char padC4[8];
    char fCC[4];
    int fD0;
    char padD4[0x60];
    T_134 f134;
    int f138;
} Ctx;

typedef struct Dest {
    T_D0 type;
    int pad4;
    char addr[0x10];
    int port;
    char f1C[0x18];
    int f34;
    char f38[0x40];
    char user[17];
    char pass[17];
} Dest;

typedef struct Out {
    int f0;
    int err;
    Conn *conn;
} Out;

typedef struct Timer { int d[4]; } Timer;

typedef struct NetOps {
    int (*create)(int *, Params *);
    char pad4[0x18];
    int (*close)(int);
    int pad20;
    int (*poll)(int, int);
    char pad28[0x38];
    void (*init)(Params *);
} NetOps;
typedef struct Ops2 {
    int pad0;
    int (*f4)(Conn *, int, void *);
} Ops2;
typedef struct Ops3 {
    char pad[0x80];
    void (*copy)(void *, void *);
} Ops3;
typedef struct Ops4 {
    char pad[0x44];
    void (*f44)(Conn *, int);
} Ops4;

extern NetOps *D_0064B4A8[];
extern Ops2 *D_0064B4AC;
extern Ops3 *D_0064B4B0;
extern Ops4 *D_0064B4B4;
extern int D_0064B4E4;
extern int D_0064B4E8;

void *memcpy(void *, const void *, unsigned);
void *func_005A48D8(void *, int, unsigned);
int func_00531218(int);
int func_005344F8(void *);
int func_00535780(int);
Conn *func_00535B08(void);
int func_00535B20(int, Conn *);
void func_00535BF0(Conn *);
int func_00535DF0(Conn *, void *);
void func_0053A860(Timer *);
int func_0053A890(Timer *, unsigned *);
void func_00533318(void);
void func_005335E8(void);
void func_005327B0(void);
void func_00532FF8(void);
void func_00536CA0(void);

int func_00533790(Ctx *ctx, Dest *dst, Out *out)
{
    Params prm;
    Timer tm;
    char buf[0x100];
    Event ev1;
    Event ev2;
    int sock;
    unsigned elapsed = 0;
    u16 len = 0;
    char *ptr = 0;
    Conn *conn;
    int r = 1;
    int h;

    if (out == 0) return 0x17;
    out->f0 = r;
    out->err = 3;
    out->conn = 0;
    if (ctx == 0) {
        out->err = 0x17;
        return 0x17;
    }
    if (dst == 0) {
        out->err = 0x17;
        return 0x17;
    }
    if (ctx->f0 == 0) {
        out->err = 0x26;
        return 0x26;
    }
    if (ctx->f4 <= 0) {
        out->err = 0x17;
        return 0x17;
    }
    if (dst->type != 1 && dst->type != 3 && dst->type != 4) {
        out->err = 0x17;
        return 0x17;
    }
    if (*(int *)dst->f1C == 3) func_005344F8(dst->f1C);
    if (dst->user[0] != 0 && dst->pass[0] != 0) {
        func_005A48D8(buf, 0, 0x100);
        ptr = buf;
        memcpy(ptr, dst->user, 17);
        ptr += 17;
        memcpy(ptr, dst->pass, 17);
        ptr += 17;
        len = ptr - buf;
        ptr = buf;
    }
    D_0064B4A8[0]->init(&prm);
    if (dst->type == 1 || dst->type == 4) {
        prm.mode = 0;
    } else if (dst->type == 3) {
        prm.mode = 1;
        prm.f14 = ctx->f138;
    } else {
        out->err = 0x17;
        return 0x17;
    }
    D_0064B4B0->copy(prm.addr, dst->addr);
    prm.port = (u16)dst->port;
    prm.f10 = (u16)dst->f34;
    prm.f18 = dst->f38;
    prm.timeout = 15000;
    prm.data = ptr;
    prm.f24 = D_0064B4E4;
    prm.f28 = D_0064B4E8;
    prm.len = len;
    prm.cb38 = func_00533318;
    prm.cb44 = func_005335E8;
    prm.cb3C = func_005327B0;
    prm.cb40 = func_00532FF8;
    prm.cb48 = func_00536CA0;
    conn = func_00535B08();
    if (conn == 0) return 0x16;
    conn->notify = ctx->notify;
    conn->notifyArg = ctx->notifyArg;
    conn->f130 = ctx->fB0;
    prm.conn = conn;
    conn->f12C = ctx->fAC;
    r = D_0064B4A8[0]->create(&sock, &prm);
    if (r != 0) {
        int e;
        D_0064B4A8[0]->close(sock);
        if (conn->notify != 0) {
            func_005A48D8(&ev1, 0, 0x14);
            ev1.f0 = 0;
            ev1.f4 = 3;
            ev1.f8 = 1;
            ev1.fC = 3;
            ev1.f10 = conn->notifyArg;
            conn->notify(&ev1);
        }
        e = func_00535780(r);
        out->err = e;
        if (e != 0) return e;
    }
    h = func_00531218(sock);
    out->conn = conn;
    conn->f15C = h;
    conn->sock = sock;
    conn->f104 = 0x100;
    conn->f148 = dst->f34;
    conn->f150 = ctx->f4;
    conn->f134 = ctx->fB4;
    conn->f138 = ctx->fB8;
    conn->f13C = ctx->fBC;
    conn->f140 = ctx->fC0;
    conn->state = 2;
    conn->f154 = ctx->f134;
    conn->f158 = dst->type;
    conn->f100 = 0;
    out->err = func_00535B20(h, conn);
    if (out->err != 0) {
        func_00535BF0(conn);
    } else if (ctx->fD0 != 0) {
        out->err = D_0064B4AC->f4(conn, ctx->f4, ctx->fCC);
    }
    if (out->err != 0) {
        D_0064B4A8[0]->close(sock);
        if (conn->notify != 0) {
            func_005A48D8(&ev2, 0, 0x14);
            ev2.f0 = 0;
            ev2.f4 = 3;
            ev2.f8 = 1;
            ev2.fC = 3;
            ev2.f10 = conn->notifyArg;
            conn->notify(&ev2);
        }
        return out->err;
    }
    if (D_0064B4B4 != 0) D_0064B4B4->f44(conn, 0x100);
    {
        int e = func_00535DF0(conn, dst->addr);
        out->err = e;
        if (e != 0) {
            conn->state = 3;
            return e;
        }
    }
    if (conn->notify == 0) {
        func_0053A860(&tm);
        while (conn->state == 2) {
            int pr = D_0064B4A8[0]->poll(sock, 1);
            if (pr != 0) {
                conn->state = 3;
                out->err = func_00535780(pr);
                if (out->err != 0) return out->err;
            }
            func_0053A890(&tm, &elapsed);
            if (elapsed > 30000) {
                conn->state = 3;
                out->err = 3;
                return 3;
            }
        }
        if (conn->state != 1) {
            conn->state = 3;
            out->err = 3;
            return 3;
        }
    }
    out->err = 0;
    return 0;
}
