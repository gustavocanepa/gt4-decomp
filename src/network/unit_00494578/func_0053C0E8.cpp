enum Mode { MODE_ZERO=0, MODE_ONE=1, MODE_TWO=2, MODE_THREE=3 };
typedef unsigned long u64;
typedef unsigned int u32;
typedef int s32;

struct Request { Mode a; s32 size; s32 c; };

struct Socket;
struct Conn {
    Socket *handle;
    s32 sock;
    s32 flags;
    char pad0C[0x2030 - 0xC];
    s32 active;
    s32 f2034;
    char pad2038[0x2044 - 0x2038];
    s32 f2044;
    char pad2048[0x207C - 0x2048];
    char line[0x800];
    char host[0x400];
    char agent[0x200];
};

typedef s32 (*OpenCallback)(Socket **, u64, s32, Request *);
struct Iface {
    char pad00[0x14];
    // Provisional storage type: the callback address is at offset 0x14.
    // A typed function-pointer member changes EE-GCC alias scheduling.
    u32 open;
    void (*close)(Socket *);
    s32 (*write)(Socket *, char *, s32, s32 *);
    char pad20[0x6C - 0x20];
    void (*key)(u64 *);
    char pad70[0x78 - 0x70];
    void (*format)(char *, u64);
};

struct Self {
    char pad00[0x44];
    struct Conn *conn;
    s32 f48;
};

extern "C" {
extern Iface *D_0064B4B0;
extern s32 D_0086B540[];
extern char D_006C3D28[];
s32 func_0053BC28(s32 *, s32, char *);
s32 func_0053B6E8(char *, char *, u64 *, s32 *);
s32 func_00540BF8(s32 *, s32, s32);
void *func_005A48D8(void *, s32, s32);
s32 func_0057F260(const char *);
s32 func_0057DA20(char *, const char *, ...);
void func_00540EB0(s32);
s32 func_0053C0E8(struct Self *self, s32 flags, char *host);
}

s32 func_0053C0E8(struct Self *self, s32 flags, char *host) {
    struct Request req;
    u64 key;
    char name[32];
    s32 port;
    s32 written;
    s32 r;
    struct Conn *conn;

    D_0064B4B0->key(&key);
    conn = self->conn;
    conn->active = 0;
    conn->f2034 = 0;
    conn->f2044 = 0;
    r = func_0053BC28(D_0086B540, flags, conn->line);
    if (r != 0) {
        return r;
    }
    r = func_0053B6E8(self->conn->line, self->conn->host, &key, &port);
    if (r != 0) {
        return r;
    }
    if (!(flags & D_0086B540[0])) {
        return 0xD6DD;
    }
    if (flags != 0x1000 && !(flags & 0x800)) {
        return 2;
    }
    r = func_00540BF8(&self->conn->sock, 0xA, self->f48);
    if (r != 0) {
        return r;
    }
    if (self->conn->sock == 0) {
        return r;
    }
    {
        struct Iface **api = &D_0064B4B0;
        struct Request *pr = &req;
        s32 length;

        func_005A48D8(pr, 0, sizeof(req));
        req.size = 0x800;
        struct Conn *connection=self->conn;
        struct Iface *iface=D_0064B4B0;
        u64 sessionKey=key;
        req.a = MODE_ZERO;
        r = ((OpenCallback)iface->open)(&connection->handle, sessionKey, port, pr);
        if (r == 0) {
            (*api)->format(name, key);
            length = func_0057F260(host) + 0x11C;
            func_0057DA20(self->conn->line, D_006C3D28, self->conn->host, name, port, length, host);
            r = (*api)->write(self->conn->handle, self->conn->line,
                              func_0057F260(self->conn->line), &written);
            if (r == 0 && func_0057F260(self->conn->line) == written) {
                goto ok;
            }
            (*api)->close(self->conn->handle);
        }
    }
    func_00540EB0(self->conn->sock);
    return r;
ok:
    return 0;
}
