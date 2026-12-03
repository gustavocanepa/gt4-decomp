/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef float f32;

struct Body {
    char pad0[0x418];
    f32 f418;
    char pad41C[0xF98 - 0x41C];
    unsigned char slotTable[0x40];
    f32 maxSpeed;
    char padFDC[0x104A - 0xFDC];
    signed char c104A;
};
struct WheelSlot { char pad0[0x20]; f32 load; char pad24[0xEC - 0x24]; };
struct CarState {
    char pad0[0x90];
    WheelSlot wheels[4];
    char pad440[0x464 - 0x440];
    int word464;
    char pad468[0x4B1 - 0x468];
    unsigned char flags;
    char pad4B2[0x5C2 - 0x4B2];
    signed char c5C2;
};
struct Car {
    char pad0[0x10];
    Body *body;
    char pad14[0x104 - 0x14];
    CarState state;
};
struct Axles {
    unsigned char pad0;
    unsigned char count;
    char pad2[0x4 - 0x2];
    unsigned char divisor[0x10];
    unsigned char kind[4];
};
struct Grip { f32 value; char pad4[0x4]; f32 share[2]; };
struct Params { char pad0[0x4]; f32 base; f32 offset; char pad8[0x58 - 0xC]; f32 front; char pad5C[0x70 - 0x5C]; f32 a; f32 c; };
struct Record { char pad0[0x2]; signed char bias; char pad3[0x12 - 0x3]; signed char kind; char pad13[0x18 - 0x13]; f32 grade; char pad1C[0x20 - 0x1C]; f32 bank; char pad24[0x28 - 0x24]; unsigned char flat; };
struct View {
    unsigned char mode, stride;
    short unknown;
    int count;
    void *data;
};
struct Self {
    char pad0[0x1C];
    unsigned char id;
    char pad1D[0x48 - 0x1D];
    int word48;
    char pad4C_[0];
};
struct Tuning { char pad0[0x9]; unsigned char b9; unsigned char bA; char padB[0x90 - 0xB]; f32 f90; char pad94[0xAC - 0x94]; char curveA[0xC]; char curveB[0xC]; };

extern "C" Tuning D_00623E50;
extern "C" char D_00623FA8[];
extern "C" Axles *func_00359510(Body *);
extern "C" Grip *func_00360F80(Body *, int, int);
extern "C" f32 func_00359568(void *, f32);
extern "C" void func_00469F08(View *, void *, int);
extern "C" Record *func_00469FC8(View *, int);
extern "C" Params *func_00463BB8(void *) throw();
extern "C" f32 func_00463988(void *, f32, f32) throw();
extern "C" f32 func_00467470(Car *, int) throw();
extern "C" int TireWearParameters__isAvailable(void *);
extern "C" f32 func_0057D2B8(f32);


static inline int axleKind(Axles *a, int i) { return i < a->count ? a->kind[i] : 0; }
#define F(p, t, o) (*(t *)((char *)(p) + (o)))

static inline f32 root(f32 x) { f32 r; __asm__ volatile("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }

extern "C" f32 func_004674F0(char *self, int index) {
    f32 share[2];
    View view;
    Car *car = F(self, Car *, 0xE8);
    Body *body = car->body;
    CarState *s = &car->state;
    Axles *axles = func_00359510(body);
    func_00469F08(&view, F(self, void *, 0xEC), F(self, unsigned char, 0x1C));
    Record *rec = func_00469FC8(&view, index);
    int kind = rec->kind;
    f32 grade = rec->grade;
    f32 front = func_00463BB8(self)->front;
    Grip *g0 = func_00360F80(body, F(axles, unsigned char, 0xC), kind);
    Grip *g1 = func_00360F80(body, F(axles, unsigned char, 0xD), kind);
    if (body->c104A || s->c5C2) front = (front + 0.5f) * 0.5f;
    share[0] = front * g0->share[kind] * g0->value;
    share[1] = (1.0f - front) * g1->share[kind] * g1->value;
    f32 k = func_00467470(F(self, Car *, 0xE8), kind);
    share[0] *= k;
    share[1] *= k;
    f32 force;
    if (TireWearParameters__isAvailable(F(self, char *, 0xE4) + 4) && !(s->flags & 0x10)) {
        force = 0.0f;
        for (int i = 0; i < axles->count; i++) {
            int a = axleKind(axles, i);
            force += F(self, Car *, 0xE8)->state.wheels[i].load * share[a] / (f32)axles->divisor[a];
        }
    } else {
        force = share[0] + share[1];
    }
    if (s->c5C2) force *= 0x1.ccccccp-1f;
    f32 bank = rec->bank;
    if (0.0f <= grade) {
        force *= grade;
        if (bank < 0.0f) force /= func_0057D2B8(bank) + 1.0f;
    } else {
        force *= -grade;
        if (0.0f < bank) force /= 1.0f - func_0057D2B8(bank);
    }
    Params *p = func_00463BB8(self);
    f32 c = p->c;
    f32 d = 1.0f;
    if (rec->flat == 1) c = 0.0f;
    f32 a = p->a;
    d += c;
    f32 v;
    for (int i = 2;;) {
        d = root(force * d);
        i--;
        v = d;
        d = a * v * v + 1.0f + c;
        if (i < 0) break;
    }
    Params *q = func_00463BB8(self);
    f32 scale = F(self, f32, 0xB8);
    f32 base = q->base;
    f32 offset = q->offset;
    int mode = F(s, unsigned char, 0x466);
    if (F(s, signed char, 0x466) == 0) scale = 1.0f;
    if (D_00623E50.bA && (unsigned)(mode - 1) < 2 && !F(s, unsigned char, 0x467)) {
        f32 x = func_00359568(D_00623E50.curveA, scale);
        scale += func_00463988(self, x, func_00359568(D_00623E50.curveB, scale));
    }
    base *= scale;
    if ((s->word464 & 0xFFFF0000) == 0x10000) base *= F(self, f32, 0x74);
    if (D_00623E50.b9 && ((F(self, int, 0x48) & 0xFF00FF00) || F(self, signed char, 0x4C) || F(self, signed char, 0x4A))) {
        f32 f = D_00623E50.f90;
        f32 w = F(self, f32, 0xC0);
        if (F(s, signed char, 0x466) == 0) w = 1.0f;
        f *= w;
        base *= 1.0f - f;
    }
    f32 bias = 0.0f;
    if (rec->bias != -128) bias = rec->bias;
    offset += bias * 0x1.1c71c6p-2f;
    if (!body->slotTable[kind]) base *= func_00359568(D_00623FA8, body->f418);
    f32 r = base * v + offset;
    if (body->maxSpeed < r) r = body->maxSpeed;
    else if (r < 0x1.638e36p+2f) r = 0x1.638e36p+2f;
    return r;
}
