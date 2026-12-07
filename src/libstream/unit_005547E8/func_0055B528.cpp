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
struct Channel {
    u8 unk0;
    u8 sustain;
    u8 volume;
    u8 expression;
    u8 pan;
    u8 modulation;
    u8 breath;
    u8 unk7;
    u8 reverb;
    char pad9[3];
    int left;
    int right;
    char pad14[8];
};
struct Stream {
    char pad00[0x28];
    long long id;
    int owner;
    int state;
    int savedState;
    char pad3C[8];
    float tempo;
    char pad48[4];
    float time;
    int loop;
    u8 *base;
    Reader reader;
    char pad5C[0xC];
    Channel channels[16];
    float savedTempo;
    float savedTime;
    u8 *savedPtr;
};
extern char D_00655340[];
extern "C" void func_00576100(void *);
extern "C" void func_00576140(void *);
extern "C" Request *__11VoiceFilterUx(Request *, long long);
extern "C" void func_0055C9A0(int, Request *, void (*)(), int, int);
extern "C" void func_0055CEE8();
extern "C" void func_0055CF08();
extern "C" void func_0055CF28();
extern "C" void func_0055D2C0(Request *, int, int);
extern "C" void func_0055D340(Request *, int, int);
extern "C" void func_0055D300(Request *, int, int);

extern "C" void func_0055B528(Stream *s)
{
    int channel = s->state & 0xF;
    int control = s->reader.get();
    /* Read directly, not through Reader::get(): the inline's result temporary would make
       `value` a copy that gcse propagates away, and `value %= 3` (case 94) must write back
       into the same pseudo ($s0) as retail does. */
    int value = *s->reader.ptr++;
    if (control < 0x62) {
        Request req;
        Channel *c = &s->channels[channel];
        __11VoiceFilterUx(&req, s->id);
        req.bank = channel;
        req.flags |= 0x40;
        func_00576100(D_00655340);
        switch (control) {
        case 1:
            c->modulation = value;
            func_0055C9A0(req.handle, &req, func_0055CF08, value, 0);
            break;
        case 2:
            c->breath = value;
            func_0055C9A0(req.handle, &req, func_0055CEE8, value, 0);
            break;
        case 7:
            c->volume = value;
            func_0055D2C0(&req, 3, value);
            break;
        case 11:
            c->expression = value;
            func_0055D2C0(&req, 4, value);
            break;
        case 10:
            c->pan = value;
            func_0055D340(&req, 2, value);
            break;
        case 64:
            c->sustain = value;
            if (value == 0) {
                func_0055C9A0(req.handle, &req, func_0055CF28, 0, 0);
            }
            break;
        case 91:
            c->reverb = value;
            break;
        case 94: {
            value %= 3;
            int right = 0x3FFF;
            int left = 0x3FFF;
            if (value == 1) {
                left = -0x3FFF;
            } else if (value == 2) {
                right = -0x3FFF;
            }
            c->left = left;
            c->right = right;
            func_0055D300(&req, left, right);
            break;
        }
        }
        func_00576140(D_00655340);
    } else {
        switch (control) {
        case 99:
            switch (value) {
            case 20:
                {
                    float tempo = s->tempo;
                    float time = s->time;
                    int state = s->state;
                    s->savedPtr = s->reader.ptr;
                    s->savedTempo = tempo;
                    s->savedTime = time;
                    s->savedState = state;
                }
                break;
            case 30:
                if (s->loop != 127) {
                    s->loop--;
                }
                if (s->loop != 0) {
                    s->state = s->savedState;
                    s->reader.ptr = s->savedPtr;
                    float tempo = s->savedTempo;
                    float time = s->savedTime;
                    s->tempo = tempo;
                    s->time = time;
                }
                break;
            }
            break;
        case 102:
            s->loop = value;
            break;
        }
    }
}
