/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned char u8;
struct Request {
    int handle;
    char pad04[0x18];
    int owner;
    char pad20[8];
    int bank;
    int program;
    unsigned int flags;
    char pad34[0xC];
};
struct Reader {
    u8 *ptr;
    u8 get() { return *ptr++; }
};
struct Stream {
    char pad00[0x28];
    long long id;
    int owner;
    char pad34[0x10];
    int tick;
    char pad48[4];
    float time;
    int loop;
    u8 *base;
    Reader reader;
    char pad5C[0xC];
    int pending;
};
extern "C" long long func_0055A810(Stream *);
extern "C" void __11VoiceFilterUx(Request *, long long);
extern "C" void func_0055C9A0(int, Request *, void (*)(), int, int);
extern "C" void func_0055CEE8();
extern "C" void func_0055CF08();
extern "C" void func_0055D280(Request *, int, int);
extern "C" void func_0055D200(Request *, int, int);
extern "C" void func_0055D240(Request *, int, int);

extern "C" void func_0055AF48(Stream *s)
{
    u8 status = s->reader.get();
    u8 data1 = s->reader.get();
    u8 data2 = s->reader.get();
    u8 data3 = s->reader.get();
    if (status == 0x60) {
        int offset = (data2 << 8) | data1;
        if (data3 != 0) {
            if (s->loop == data3) {
                s->loop = 0;
                return;
            }
            s->loop++;
        }
        s->tick = 0;
        s->pending = 1;
        s->time = 0.0f;
        s->time += (float)(unsigned long long)func_0055A810(s);
        s->reader.ptr = s->base + offset;
    } else if (status < 3) {
        Request req;
        __11VoiceFilterUx(&req, s->id);
        req.bank = data2;
        req.program = data3;
        req.flags |= 0xC0;
        if (status == 1) {
            func_0055C9A0(req.handle, &req, func_0055CEE8, data1, 0);
        } else {
            func_0055C9A0(req.handle, &req, func_0055CF08, data1, 0);
        }
    } else {
        Request req;
        __11VoiceFilterUx(&req, s->id);
        u8 extra = s->reader.get();
        int length = data1 * 1000 / 15;
        req.owner = s->owner;
        req.bank = data3;
        req.program = extra;
        req.flags |= 0xC8;
        switch (status) {
        case 7:
            func_0055D280(&req, length, data2);
            break;
        case 10:
            func_0055D200(&req, length, data2);
            break;
        default:
            func_0055D240(&req, length, (signed char)data2 * 1200000 / 1000000);
            break;
        }
    }
}
