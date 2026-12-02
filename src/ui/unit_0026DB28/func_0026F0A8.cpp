typedef float f32;
typedef int s32;

extern "C" f32 func_0057D118(f32 y, f32 x); /* atan2f */

static inline f32 sqrtf_(f32 x) {
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

struct Sensor {
    char pad00[0xC];
    f32 limit; /* largest angle, in degrees, that still counts as seen */
    s32 flip;  /* measure from the far edge (x1) instead of the near one */
    char pad14[4];
    f32 x0, z0, x1, z1;
};

/* The distance and the angle to the other box once the nearer edge offset (dx) and the gap along z
   (dz) are known. The original has this tail in both arms of the z test (the argument copies are
   scheduled inside each arm, after that arm's own subtraction, and only then merged by the
   cross-jump pass), so it is a macro here and not a block after the if. */
#define MEASURE()                                                          \
    {                                                                      \
        f32 dz2 = dz * dz;                                                 \
        f32 deg = func_0057D118(dz, dx) / 0x1.921fb4p1f * 180.0f;          \
        ret = 1;                                                           \
        *dist = sqrtf_(dx * dx + dz2);                                     \
        *angle = deg;                                                      \
        if (!(deg < self->limit)) ret = 0;                                 \
    }

/* dx = whichever of a, b is closer to zero */
#define NEARER_EDGE()                                                      \
    {                                                                      \
        f32 fa = a;                                                        \
        if (fa < 0.0f) fa = -a;                                            \
        f32 fb = b;                                                        \
        if (fb < 0.0f) fb = -b;                                            \
        if (fa < fb) dx = a; else dx = b;                                  \
    }

extern "C" s32 func_0026F0A8(Sensor *self, f32 *box, f32 *other, f32 *dist, f32 *angle) {
    s32 ret;
    f32 a, b, dx, dz, o3, cb, cs;

    *angle = 0.0f;
    *dist = 10000.0f;
    ret = 0;
    cb = (box[0] + box[2]) * 0.5f;
    cs = (self->x0 + self->x1) * 0.5f;
    if (cs < cb) {
        a = other[0] - self->x0 + 1.0f;
        b = other[2] - self->x0 + 1.0f;
        if (self->flip) {
            a = other[0] - self->x1 + 1.0f;
            b = other[2] - self->x1 + 1.0f;
        }
        o3 = other[3];
        dz = self->z0;
        if (o3 <= dz) {
            /* the other box ends before this one starts */
            NEARER_EDGE();
            dz -= o3;
            MEASURE();
        } else {
            dz = self->z1;
            if (!(dz <= other[1])) goto overlap;
            /* the other box starts after this one ends */
            NEARER_EDGE();
            dz = other[1] - dz;
            MEASURE();
        }
        goto done;
    overlap:
        /* the boxes overlap along z: only the x offsets count */
        if (0.0f <= a) {
            if (0.0f <= b) {
                if (a < b) *dist = a; else *dist = b;
            } else {
                *dist = a;
            }
            ret = 1;
        } else if (0.0f <= b) {
            *dist = b;
            ret = 1;
        }
    }
done:
    return ret;
}
