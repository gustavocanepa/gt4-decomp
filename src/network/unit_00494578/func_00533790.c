/* Opens a connection to the destination dst for the session ctx and reports through out (f0 = 1, err,
 * conn). Returns 0x17 for a null out, ctx or dst, a ctx with no peer count (f4 <= 0) or a destination
 * type other than 1, 3 or 4, and 0x26 for an inactive ctx; out->err gets the same code. A type-3 account
 * block is refreshed first (func_005344F8). With both a user name and a password they are packed into a
 * 34-byte login buffer. The service (D_0064B4A8) fills default parameters, which get mode 0 (types 1 and
 * 4) or mode 1 with ctx->f138 (type 3), the address, ports, timeout 15000, login data and the five
 * protocol callbacks. A new connection (0x16 if none) takes the session's notify and close handlers, is
 * passed to the service as the callbacks' user pointer, and the service creates the socket; a failure
 * closes it, sends a close event (type 3) to the notify handler and returns the translated error unless
 * func_00535780 maps it to 0. The connection then records the socket, its handle, the remaining handlers
 * and the destination, and is registered (func_00535B20, which unregisters it on failure) and, when
 * ctx->fD0 is set, joined through D_0064B4AC; any error closes the socket, notifies and returns it. Then
 * the optional monitor D_0064B4B4 is told and func_00535DF0 connects (an error closes the connection).
 * Without a notify handler it polls the service until the state leaves CONNECTING, failing with 3 after
 * 30000 ms or when it does not end OPEN. Returns 0 on success. */
typedef unsigned short u16;
typedef enum ConnState { CONN_IDLE, CONN_OPEN, CONN_CONNECTING, CONN_CLOSED } ConnState;
typedef enum LinkKind { LINK_NONE } LinkKind;
typedef enum DestKind { DEST_0, DEST_1 } DestKind;
struct Event;
typedef void (*EventCb)(struct Event *);
typedef int (*DataCb)(void *, int);

typedef struct Event {
    int f0;
    int f4;
    int f8;
    int fC;
    void *f10;
} Event;

typedef struct Callbacks {
    EventCb notify;
    void *notifyArg;
    EventCb onClose;
    void *closeArg;
    DataCb onRecv;
    void *recvArg;
    DataCb onSend;
    void *sendArg;
} Callbacks;

typedef struct Conn {
    char pad0[0x100];
    LinkKind f100;
    int f104;
    char pad108[0x1C];
    Callbacks cb;
    ConnState state;
    int f148;
    int pad14C;
    int f150;
    int f154;
    DestKind f158;
    int f15C;
    int sock;
} Conn;

typedef struct Token { double value; } __attribute__((packed)) Token;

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
    void *user;
    void (*onOpen)(Conn *, int, int, int, unsigned);
    void (*onRecv)(Conn *, int, Token, int);
    void (*onSend)(char *, int, int, int);
    void (*onClose)(Conn *);
    void (*onLog)(int, unsigned char, int, int, int, int, int);
    int pad4C;
} Params;

typedef struct Ctx {
    int f0;
    int f4;
    char pad8[0x9C];
    Callbacks cb;
    char padC4[8];
    char fCC[4];
    int fD0;
    char padD4[0x60];
    int f134;
    int f138;
} Ctx;

typedef struct Account {
    int kind;
    char data[0x14];
} Account;

typedef struct Dest {
    DestKind type;
    int pad4;
    char addr[0x10];
    int port;
    Account account;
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

extern NetOps *D_0064B4A8;
extern Ops2 *D_0064B4AC;
extern Ops3 *D_0064B4B0;
extern Ops4 *D_0064B4B4;
extern int D_0064B4E4;
extern int D_0064B4E8;

void *memcpy(void *, const void *, unsigned);
void *func_005A48D8(void *, int, unsigned);
int func_00531218(int);
int func_005344F8(Account *);
int func_00535780(int);
Conn *func_00535B08(void);
int func_00535B20(int, Conn *);
void func_00535BF0(Conn *);
int func_00535DF0(Conn *, void *);
void func_0053A860(Timer *);
int func_0053A890(Timer *, unsigned *);
void func_00533318(Conn *, int, int, int, unsigned);
void func_005335E8(Conn *);
void func_005327B0(Conn *, int, Token, int);
void func_00532FF8(char *, int, int, int);
void func_00536CA0(int, unsigned char, int, int, int, int, int);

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
    int ret = 1;
    int h;

    if (out == 0) return 0x17;
    out->f0 = ret;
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
    if (dst->account.kind == 3) func_005344F8(&dst->account);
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
    D_0064B4A8->init(&prm);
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
    prm.onOpen = func_00533318;
    prm.onClose = func_005335E8;
    prm.onRecv = func_005327B0;
    prm.onSend = func_00532FF8;
    prm.onLog = func_00536CA0;
    conn = func_00535B08();
    if (conn == 0) return 0x16;
    conn->cb.notify = ctx->cb.notify;
    conn->cb.notifyArg = ctx->cb.notifyArg;
    conn->cb.onClose = ctx->cb.onClose;
    conn->cb.closeArg = ctx->cb.closeArg;
    prm.user = conn;
    ret = D_0064B4A8->create(&sock, &prm);
    if (ret != 0) {
        int e;
        D_0064B4A8->close(sock);
        if (conn->cb.notify != 0) {
            func_005A48D8(&ev1, 0, 0x14);
            ev1.f0 = 0;
            ev1.f4 = 3;
            ev1.f8 = 1;
            ev1.fC = 3;
            ev1.f10 = conn->cb.notifyArg;
            conn->cb.notify(&ev1);
        }
        e = func_00535780(ret);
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
    conn->cb.onRecv = ctx->cb.onRecv;
    conn->cb.recvArg = ctx->cb.recvArg;
    conn->cb.onSend = ctx->cb.onSend;
    conn->cb.sendArg = ctx->cb.sendArg;
    conn->state = CONN_CONNECTING;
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
        D_0064B4A8->close(sock);
        if (conn->cb.notify != 0) {
            func_005A48D8(&ev2, 0, 0x14);
            ev2.f0 = 0;
            ev2.f4 = 3;
            ev2.f8 = 1;
            ev2.fC = 3;
            ev2.f10 = conn->cb.notifyArg;
            conn->cb.notify(&ev2);
        }
        return out->err;
    }
    if (D_0064B4B4 != 0) D_0064B4B4->f44(conn, 0x100);
    {
        int e = func_00535DF0(conn, dst->addr);
        out->err = e;
        if (e != 0) {
            conn->state = CONN_CLOSED;
            return e;
        }
    }
    if (conn->cb.notify == 0) {
        func_0053A860(&tm);
        while (conn->state == CONN_CONNECTING) {
            int pr = D_0064B4A8->poll(sock, 1);
            if (pr != 0) {
                conn->state = CONN_CLOSED;
                out->err = func_00535780(pr);
                if (out->err != 0) return out->err;
            }
            func_0053A890(&tm, &elapsed);
            if (elapsed > 30000) {
                conn->state = CONN_CLOSED;
                out->err = 3;
                return 3;
            }
        }
        if (conn->state != CONN_OPEN) {
            conn->state = CONN_CLOSED;
            out->err = 3;
            return 3;
        }
    }
    out->err = 0;
    return 0;
}
