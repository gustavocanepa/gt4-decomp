/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Picks and starts the next action for the target objects of slot idx (stride 0x19C, slot data at +0x10, active
 * object stored at +0x13C). A level from race__readFloatAt0x18_00400BA0 selects one of four weight tables (D_006210B8/E0/108/130),
 * func_003765F0 draws a state from it, and func_003FD620 may first hand over to the objects at slot+0x158 (result 1)
 * or slot+0x148 (result 3). The state then starts one of the slot objects (+0x170 with variant 0..2, +0x178, +0x164
 * with a kind derived from the state) or defers to func_00376238 / func_00375F58; when nothing could be started a
 * new state is drawn from D_00621108. Returns whether a hand-over happened (sibling of func_00377170; meaning of the
 * states and tables is purpose unknown). */
typedef int s32;
typedef short s16;
typedef float f32;

template <class T> struct VE { s16 delta, index; T fn; };

struct Tgt {
    char *vt;
    char pad4[0x180];
    s32 i184;
    char pad188[4];
    s32 i18C;
    char pad190[0xA4];
    f32 f234;
};

struct Ctx {
    char pad0[0xC];
    s16 s0C;
    char padE[2];
    char *p10;
};

struct Slot {
    char pad0[0x148];
    Tgt *t148;
    char pad14C[0x158 - 0x14C];
    Tgt *t158;
    char pad15C[0x164 - 0x15C];
    Tgt *t164;
    char pad168[0x170 - 0x168];
    Tgt *t170;
    char pad174[4];
    Tgt *t178;
};

struct Obj {
    char *vt;
};

extern f32 D_006210B8[], D_006210E0[], D_00621108[], D_00621130[];
extern const char D_0069F9F0[];

extern "C" f32 race__readFloatAt0x18_00400BA0(void *);

extern "C" s32 func_0057DA20(char *, const char *, ...);
extern "C" s32 race__returnZero_0035C7C0(s32);
extern "C" f32 func_00578598(void *);
extern "C" s32 func_003765F0(f32 *, f32);
extern "C" s32 func_003FD620(void *, s32, Ctx *, s32, s32 *);
extern "C" s32 func_00376238(Obj *, s32, void *, Ctx *, f32, void *);
extern "C" s32 func_00375F58(Obj *, s32, void *, Ctx *, s32, f32, void *, s32);

static inline Tgt *get(Obj *self, s32 idx)
{
    VE<Tgt *(*)(void *, s32)> *e = (VE<Tgt *(*)(void *, s32)> *)(self->vt + 0xD8);
    return e->fn((char *)self + e->delta, idx);
}

static inline s32 kind(Tgt *t)
{
    VE<s32 (*)(void *)> *e = (VE<s32 (*)(void *)> *)(t->vt + 0xB8);
    return e->fn((char *)t + e->delta);
}

static inline void call(Tgt *t, s32 off)
{
    VE<void (*)(void *)> *e = (VE<void (*)(void *)> *)(t->vt + off);
    e->fn((char *)t + e->delta);
}

extern "C" s32 func_00376638(Obj *self, s32 idx, char *source, Ctx *ctx, s32 arg4)
{
    char text[0x200];
    void *rng = (char *)self + 4;
    s32 hit;
        char *saved = source;
    s32 ret = 1;
    Slot *slot = (Slot *)((char *)self + idx * 0x19C + 0x10);
    s32 field80 = *(s32 *)(source + 0x80);
    f32 level = race__readFloatAt0x18_00400BA0((char *)self + 0xB80);
    const char *fmt = D_0069F9F0;
    func_0057DA20(text, fmt, level);
    f32 *table = D_006210E0;
    if (level > 0x1.f33332p+2f)
        table = D_00621108;
    if (level < 2.0f)
        table = D_006210B8;
    if (ctx->p10 != 0 && race__returnZero_0035C7C0(*(s32 *)(ctx->p10 + 0x18)) != 0)
        table = D_00621130;
    s32 state = func_003765F0(table, func_00578598(rng));
    s32 r = func_003FD620(saved, arg4, ctx, 0, &hit);
    switch (r) {
    case 1: {
        Tgt *t = slot->t158;
        ret = 0;
        Tgt *cur = get(self, idx);
        s32 ok = 1;
        if (cur == t)
            ok = t->i184 != ctx->s0C;
        if (ok) {
            ret = 1;
            VE<void (*)(void *, Ctx *)> *e = (VE<void (*)(void *, Ctx *)> *)(t->vt + 0x138);
            e->fn((char *)t + e->delta, ctx);
            *(Tgt **)((char *)self + idx * 0x19C + 0x13C) = t;
        }
        state = -1;
        break;
    }
    case 3: {
        Tgt *t = slot->t148;
        s32 ok = 1;
        ret = 0;
        if (get(self, idx) == t && t->i18C == (s32)ctx->p10)
            ok = kind(t) != 0;
        if (ok) {
            ret = 1;
            VE<void (*)(void *, Ctx *, s32)> *e = (VE<void (*)(void *, Ctx *, s32)> *)(t->vt + 0x140);
            e->fn((char *)t + e->delta, ctx, 0);
            call(t, 0x168);
            t->f234 = 0.5f;
            call(t, 0x170);
            *(Tgt **)((char *)self + idx * 0x19C + 0x13C) = t;
        }
        state = -1;
        break;
    }
    }
    for (;;) {
        Tgt *t;
        switch (state) {
        case 0:
            func_00376238(self, idx, saved, ctx, level, rng);
            goto done;
        case 1:
            t = slot->t170;
            {
                VE<void (*)(void *, s32, Ctx *, s32, f32)> *e = (VE<void (*)(void *, s32, Ctx *, s32, f32)> *)(t->vt + 0x138);
                e->fn((char *)t + e->delta, field80, ctx, 0, level);
            }
            *(Tgt **)((char *)self + idx * 0x19C + 0x13C) = t;
            goto done;
        case 2:
            t = slot->t170;
            {
                VE<void (*)(void *, s32, Ctx *, s32, f32)> *e = (VE<void (*)(void *, s32, Ctx *, s32, f32)> *)(t->vt + 0x138);
                e->fn((char *)t + e->delta, field80, ctx, 1, level);
            }
            *(Tgt **)((char *)self + idx * 0x19C + 0x13C) = t;
            goto done;
        case 3:
            t = slot->t170;
            {
                VE<void (*)(void *, s32, Ctx *, s32, f32)> *e = (VE<void (*)(void *, s32, Ctx *, s32, f32)> *)(t->vt + 0x138);
                e->fn((char *)t + e->delta, field80, ctx, 2, level);
            }
            *(Tgt **)((char *)self + idx * 0x19C + 0x13C) = t;
            goto done;
        case 7: {
            t = slot->t178;
            VE<void (*)(void *, s32, f32)> *e = (VE<void (*)(void *, s32, f32)> *)(t->vt + 0x138);
            e->fn((char *)t + e->delta, field80, level);
            *(Tgt **)((char *)self + idx * 0x19C + 0x13C) = t;
            goto done;
        }
        case 4:
        case 5:
        case 6: {
            s32 k;
            switch (state) {
            case 4:
                k = 0;
                break;
            case 5:
                k = 1;
                break;
            case 6:
            default:
                k = 2;
                break;
            }
            t = slot->t164;
            VE<void (*)(void *, Ctx *, s32, s32, s32, f32)> *e = (VE<void (*)(void *, Ctx *, s32, s32, s32, f32)> *)(t->vt + 0x138);
            e->fn((char *)t + e->delta, ctx, field80, arg4, k, level);
            *(Tgt **)((char *)self + idx * 0x19C + 0x13C) = t;
            if (t->i18C == 0) {
                state = func_003765F0(D_00621108, func_00578598(rng));
                break;
            }
            goto done;
        }
        case -1:
            goto done;
        case 8:
        default:
            if (func_00375F58(self, idx, saved, ctx, arg4, level, rng, 0) != 0)
                goto done;
            state = func_003765F0(D_00621108, func_00578598(rng));
            break;
        }
    }
done:
    return ret;
}
