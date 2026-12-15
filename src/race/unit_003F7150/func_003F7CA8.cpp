/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned char u8;
typedef float f32;

/* Per-wheel byte tables returned by func_00359510 (same record as func_0036A578 and
   func_003458D0). The original indexes every table from one of two bases, +4 or +0xC,
   with the index biased by 0x10 or 0x30. Writing it that way keeps the shared `idx + 0x10`
   and the base registers the retail code uses:
     baseC[i + 0x10]  drive mode of wheel i (0 = subtract, 1 = add, <2 = scaled)
     baseC[i + 0x30]  signed direction of wheel i (>0 positive, <0 negative)
     base4[i + 0x10]  offset-table slot of wheel i */
struct Info {
    char pad0;
    u8 count;
    char pad2[2];
    u8 base4[8];
    u8 baseC[0x40];
};
struct Obj {
    char pad0[0x10C];
    f32 scale[2];           /* chosen by mode, flipped for negative input */
    char pad114[0x1008 - 0x114];
    f32 offset[0x31];       /* indexed by the wheel's slot */
    char pad10CC[0x10CC - 0x1008 - 0x31 * 4];
    f32 reverseGain;
    u8 reverseEnabled;
};

extern "C" Info *func_00359510(Obj *);

static inline int isPositive(Info *info, int i) {
    if (i >= info->count) return 0;
    return (signed char)info->baseC[i + 0x30] > 0;
}
static inline unsigned isNegative(Info *info, int i) {
    unsigned r = 0;
    if (i < info->count) r = (unsigned)(signed char)info->baseC[i + 0x30] >> 31;
    return r;
}
static inline u8 slot(Info *info, int i) {
    u8 r = 0;
    if (i >= info->count) return r;
    r = info->base4[i + 0x10];
    return r;
}

/* Wheel `idx`'s contribution for input `v`: scaled input when the wheel points the
   positive way, the reverse-gain term when it points the negative way, then the wheel's
   offset added or subtracted according to its mode. */
extern "C" f32 func_003F7CA8(Obj *self, s32 idx, f32 v) {
    Info *info = func_00359510(self);
    f32 r = 0.0f;
    if (isPositive(info, idx)) {
        u8 m = info->baseC[idx + 0x10];
        r = v;
        if (m < 2) {
            if (v >= 0.0f)
                r *= self->scale[m];
            else
                r *= self->scale[1 - m];
        }
    } else if (isNegative(info, idx)) {
        r = 0.0f;
        int on = 0;
        if (self->reverseEnabled == 1) {
            on = 1;
            r = -v * self->reverseGain;
        }
        if (on) {
            u8 m = info->baseC[idx + 0x10];
            if (m < 2) {
                if (v >= 0.0f)
                    r *= self->scale[m];
                else
                    r *= self->scale[1 - m];
            }
        }
    }
    u8 mode = info->baseC[idx + 0x10];
    f32 o = self->offset[slot(info, idx)];
    if (mode == 0)
        r -= o;
    else if (mode == 1)
        r += o;
    return r;
}
