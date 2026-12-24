struct Conn;
struct Request {
    int a, b, port, c, d, mode, e;
    void (*cb1C)(); void (*cb20)(); void (*cb24)(); void (*cb28)(); void (*cb2C)();
    Conn *owner;
};
struct Conn { char pad[0x164]; int handle; };
struct Api { int (*open)(Request *, int *); void (*close)(int); };
extern Api *D_0064B4B8;
extern int D_0064B4F8;
extern "C" void *func_005A48D8(void *, int, unsigned int);
extern "C" void func_005366B8();
extern "C" void func_00536758();
extern "C" void func_005368F8();
extern "C" void func_00536A78();
extern "C" void func_00536C40();


extern "C" int func_00532EA0(Conn *self, int a, int b, int c, int d, int flag, int e)
{
    if (self->handle == 0) {
        Request req;
        int mode;
        switch (flag) {
        case 0: mode = 1; break;
        case 1: mode = 0; break;
        default: mode = 1; break;
        }
        func_005A48D8(&req, 0, sizeof(req));
        req.a = a;
        req.b = b;
        req.port = D_0064B4F8;
        req.c = c;
        req.d = d;
        req.mode = mode;
        req.e = e;
        req.cb1C = func_005366B8;
        req.cb20 = func_00536758;
        req.cb24 = func_005368F8;
        req.cb28 = func_00536A78;
        req.cb2C = func_00536C40;
        req.owner = self;
        if (D_0064B4B8->open(&req, &self->handle) != 0) {
            D_0064B4B8->close(self->handle);
            self->handle = 0;
            return 0x25;
        }
    }
    return 0;
}
