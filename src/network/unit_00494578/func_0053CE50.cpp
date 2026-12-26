/* compiler: ee-gcc2.96-as2004g */
struct Session;
struct Token { double value; } __attribute__((packed));
struct Args { char name[12][256]; char value[12][256]; unsigned int count; };
struct Self;
struct Conn {
    void *session;
    int handle;
    int user;
    int padC;
    int timer;
    char pad14[0x1024 - 0x14];
    int code;
    char pad1028[0x2030 - 0x1028];
    int phase;
    int pad2034;
    int found;
    char pad203C[0x2048 - 0x203C];
    unsigned int total;
    unsigned int index;
    char pad2050[0x2064 - 0x2050];
    void (*cb)(Session *, int, int, unsigned int);
    char pad2068[0x2A7C - 0x2068];
    char buf[0x100];
};
struct Self {
    int first;
    Token id;
    char padC[8];
    unsigned int port;
    unsigned int cur;
    char pad1C[0x3C - 0x1C];
    int busy;
    int pad40;
    Conn *conn;
};
struct Ops {
    char pad0[0x18];
    void (*release)(void *);
    char pad1C[0x74 - 0x1C];
    int (*compare)(double, double);
    char pad78[8];
    void (*parse)(Token *, const char *);
};
extern "C" Ops *D_0064B4B0;
extern "C" char D_006C40D8[], D_006C41B8[], D_006C41D0[], D_006C41E0[], D_006C41F0[], D_006C41F8[], D_006C4208[], D_006C4238[];
extern "C" int func_0053BD78(Self *, int *) throw();
extern "C" int func_0053A878(void *);
extern "C" int func_0053C2F0(Self *, const char *, const char *);
extern "C" void func_00540EB0(int);
extern "C" int func_00540F10(int, const char *, int, int);
extern "C" int func_00540F98(int, Args **);
extern "C" int func_0057DA20(char *, const char *, ...);
extern "C" int func_00594470(const char *, const char *, unsigned int);
extern "C" void *func_005A48D8(void *, int, unsigned int);
extern "C" long func_005A7170(const char *, char **, int) throw();
static inline int compare(double a, double b) { return D_0064B4B0->compare(a, b); }
#define RESTART()     if (self->conn->phase == 0) {         self->conn->total = 0x20;         self->conn->index = 0;         self->cur = 0;         self->conn->phase = 1;         self->conn->found = 0;     } else {         self->conn->index = self->conn->total;     }

#define RESTART2() {     Conn *c = self->conn;     if (c->phase == 0) {         c->total = 0x20;         c->index = 0;         self->cur = 0;         c->phase = 1;         c->found = 0;     } else {         c->index = c->total;     } }

extern "C" int func_0053CE50(Session *session)
{
    Self *self=(Self *)session;
    Token tmp;
    int status = 0;
    int err = func_0053BD78(self, &status);

    if (err != 0 || status != 0) {
        if (self->conn->code == 200 && status != 0) {
            {
                int e2;
                if (self->conn->phase == 0) {
                    char *str = 0;
                    e2 = func_00540F10(self->conn->handle, D_006C40D8, 0, 1);
                    if (e2 == 0) {
                        e2 = func_00540F98(self->conn->handle, (Args **)&str);
                        if (e2 == 0) {
                            self->conn->total = (int)func_005A7170(str, 0, 10);
                            self->conn->index = 0;
                            self->cur = 0;
                            self->conn->phase = 1;
                            self->conn->found = 0;
                        }
                    }
                } else {
                    Args *args = 0;
                    e2 = func_00540F10(self->conn->handle, D_006C40D8, 0, 1);
                    if (e2 == 0) {
                        e2 = func_00540F98(self->conn->handle, &args);
                        if (e2 == 0) {
                            int client = 0;
                            int udp = 0;
                            int port = 0;
                            unsigned int ext = 0;
                            unsigned int i;
                            for (i = 0; i < args->count; i++) {
                                D_0064B4B0->parse(&tmp, args->value[i]);
                                if (func_00594470(args->name[i], D_006C41B8, 256) == 0 && compare(self->id.value, tmp.value))
                                    client = 1;
                                else if (func_00594470(args->name[i], D_006C41D0, 256) == 0) {
                                    if (self->port == (int)func_005A7170(args->value[i], 0, 10))
                                        port = 1;
                                } else if (func_00594470(args->name[i], D_006C41E0, 256) == 0 && func_00594470(args->value[i], D_006C41F0, 256) == 0)
                                    udp = 1;
                                else if (func_00594470(args->name[i], D_006C41F8, 256) == 0)
                                    ext = (int)func_005A7170(args->value[i], 0, 10);
                            }
                            if (client && udp && port) {
                                self->cur = ext;
                                self->conn->found = 1;
                            } else if (self->conn->found == 0) {
                                if (self->cur < ext) self->cur = ext;
                            }
                        }
                    }
                }
                if (e2 != 0) {
                    RESTART()
                    err = 0;
                }
            }
        } else {
            RESTART2()
        }
        func_00540EB0(self->conn->handle);
        self->conn->handle = 0;
        D_0064B4B0->release(self->conn->session);
        self->conn->session = 0;
        func_005A48D8(&self->conn->code, 0, 0x100C);
        if (self->conn->phase != 0) {
            if (self->conn->index < self->conn->total) {
                func_0057DA20(self->conn->buf, D_006C4208, self->conn->index);
                self->conn->index++;
                err = func_0053C2F0(self, D_006C4238, self->conn->buf);
                if (err == 0) {
                    func_0053A878(&self->conn->timer);
                } else {
                    if (self->conn->found == 0) {
                        if (self->cur < self->port) self->cur = self->port;
                        else self->cur++;
                    }
                    self->conn->cb(session, err, self->conn->user, self->cur);
                    self->conn->cb = 0;
                    self->busy = 0;
                }
            } else {
                if (self->conn->found == 0) {
                    if (self->cur < self->port) self->cur = self->port;
                    else self->cur++;
                }
                if (err == 0xD6DC) err = 0;
                self->conn->cb(session, err, self->conn->user, self->cur);
                self->conn->cb = 0;
                self->busy = 0;
            }
        }
    }
    return err;
}
