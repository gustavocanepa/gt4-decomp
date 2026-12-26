/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Field and packet names are inferred from EE-side data flow; the IOP-side contract is unverified. */
/* Per-tick voice update (func_0055DF70 calls it for each voice under the sound lock).
 * For an enabled voice: tracks the key-on state of its SPU2 channel (counting ticks while the
 * key is on, releasing the voice once it drops); steps the volume and pan ramps; when anything
 * changed, recomputes the left/right output levels from volume, mix, expression and the pan
 * table (silent when muted, averaged when the output mode is mono) and flags them dirty. Then
 * advances the pitch-bend ramp and the vibrato LFO and, if pitch inputs changed, converts the
 * pitch (192 steps per octave) into an SPU2 pitch word, flagged dirty.
 *
 * Flags, as the merged setters and func_0055DF70 use them: +0x1F "an input of the output levels
 * changed" and +0x20 "a pitch input changed" are set by the setters (func_0055CF68, func_0055CF88,
 * func_0055CFB8, func_0055CFD8, func_00559EB0) and consumed here; +0x2B "levels +0x96/+0x98 to send"
 * and +0x2C "pitch +0x90 to send" are set here and consumed by func_0055DF70. */
typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long u64;

/* Linear ramp stepped by func_0055D470 (or inline for the pitch-bend ramp). */
struct Ramp {
    float target;
    float speed;
    float value;
    int done;

    int active() const { return done ^ 1; }
};

struct Vibrato {
    const u8 *wave;   /* 60-step waveform */
    u32 depth;
    u32 rate;
    u32 acc;
    u32 phase;
};

struct Voice;

/* One entry per voice kind (Voice::kind, 0..6): func_0055C928 writes the level, func_0055C648 calls
 * 'released' and func_0055C860 calls 'outputModeChanged'. */
struct KindEntry {
    s32 level;
    void (*released)(Voice *);
    void (*outputModeChanged)(s32);
};

struct VoiceSystem {
    s32 outputMode;       /* 0: mono (SystemSoundGetOutputMode) */
    char ctl[2][0x24];    /* per-core effect and master volume settings */
    KindEntry kinds[7];   /* 0x4C */
};

struct Counter {
    s32 n;
    void inc() { n++; }
};

extern "C" const u8 D_006C8AC0[][2]; /* pan law: {left, right} per pan 0..127 */

static inline s32 clamp(s32 x, s32 lo, s32 hi)
{
    bool under = x < lo;
    bool over = hi < x;
    if (under) x = lo;
    if (over) x = hi;
    return x;
}

extern "C" int abs(int);

struct Voice {
    u64 selectionMask;
    VoiceSystem *system;  /* 0x08 */
    char padC[8];
    Counter keyTicks;     /* 0x14 */
    u16 channel;          /* 0x18 */
    u16 flags;            /* 0x1A */
    char pad1C;
    u8 mute;              /* 0x1D */
    u8 hold;              /* 0x1E: freezes bend/vibrato */
    u8 levelsChanged;     /* 0x1F */
    u8 pitchChanged;      /* 0x20 */
    u8 panRamping;        /* 0x21 */
    u8 bendRamping;       /* 0x22 */
    u8 volumeRamping;     /* 0x23 */
    u8 vibrato;           /* 0x24 */
    char pad25[6];
    u8 levelsDirty;       /* 0x2B */
    u8 pitchDirty;        /* 0x2C */
    char pad2D[3];
    s32 kind;             /* 0x30: 0 when free */
    s32 f34, f38, f3C, f40, f44, f48;
    s32 master;           /* 0x4C */
    s32 f50;              /* extra mix level for kind 2 */
    s32 volume;           /* 0x54 */
    s32 expression;       /* 0x58 */
    s32 mix;              /* 0x5C */
    s32 rampVolume;       /* 0x60 */
    s16 scaleL, scaleR;   /* 0x64 */
    s32 pan;              /* 0x68 */
    s32 panOffset;        /* 0x6C */
    s32 rampPan;          /* 0x70 */
    s32 f74;
    s32 root;             /* 0x78 */
    s32 note;             /* 0x7C */
    s32 transpose;        /* 0x80 */
    s32 bendRange;        /* 0x84 */
    s32 fine;             /* 0x88: 0x40 = centre */
    char pad8C[4];
    s16 pitchWord;        /* 0x90 */
    char pad92[4];
    s16 levelL, levelR;   /* 0x96 */
    char pad9A[2];
    Ramp panRamp;         /* 0x9C */
    Ramp bendRamp;        /* 0xAC */
    Ramp volumeRamp;      /* 0xBC */
    Vibrato lfo;          /* 0xCC */

    s32 currentVolume() const
    {
        s32 v = volume;
        v = v * master >> 14;
        v = v * system->kinds[kind].level >> 14;
        v = v * expression / 127;
        v = v * mix / 127;
        v = v * rampVolume / 127;
        if (kind == 2)
            v = v * f50 / 127;
        return v;
    }
    s32 currentPan() const { return clamp(pan + panOffset + rampPan - 0x80, 0, 127); }

    u16 enabled() const { return flags & 1; }
};

extern "C" s32 func_0055E6A8(s32 channel);
extern "C" void func_0055D708(Voice *voice, s32 arg);
extern "C" int func_0055D470(Ramp *ramp, s32 *value);
extern "C" u32 D_00654734;          /* vibrato rate divisor */
extern "C" const u32 D_00654738[];  /* pitch words for one octave, 192 steps */

template <class T> static inline const T &min_(const T &a, const T &b) { return b < a ? b : a; }

extern "C" void func_0055D890(Voice *p)
{
    if (p->enabled() == 0)
        return;

    if (p->kind != 0) {
        if (p->keyTicks.n == 0) {
            if (func_0055E6A8(p->channel))
                p->keyTicks.inc();
        } else {
            p->keyTicks.inc();
            if (!func_0055E6A8(p->channel))
                func_0055D708(p, 0);
        }
    }

    int changed = p->levelsChanged != 0;
    p->levelsChanged = 0;
    if (p->volumeRamping) {
        Ramp *a = &p->volumeRamp;
        if (func_0055D470(a, &p->rampVolume))
            changed = 1;
        p->volumeRamping = a->active();
    }
    if (p->panRamping) {
        Ramp *a = &p->panRamp;
        if (func_0055D470(a, &p->rampPan))
            changed = 1;
        p->panRamping = a->active();
    }

    if (changed) {
        if (p->mute) {
            p->levelL = 0;
            p->levelsDirty = 1;
            p->levelR = 0;
        } else {
            s32 pan = p->currentPan();
            s32 v = p->currentVolume();
            s32 gainL = D_006C8AC0[pan][0];
            s32 gainR = D_006C8AC0[pan][1];
            s32 l = v * gainL / 127 * p->scaleL >> 14;
            s32 r = v * gainR / 127 * p->scaleR >> 14;
            p->levelL = clamp(l, -0x4000, 0x3FFF);
            p->levelR = clamp(r, -0x4000, 0x3FFF);
            if (p->system->outputMode == 0) {
                s32 avg = (abs(p->levelL) + abs(p->levelR)) / 2;
                p->levelL = avg;
                p->levelR = avg;
            }
            p->levelsDirty = 1;
        }
    }

    int update = 0;
    s32 pitch = p->note;
    s32 fine = p->fine;
    if (p->hold == 0) {
        if (p->bendRamping) {
            Ramp *a = &p->bendRamp;
            if (a->done == 0) {
                float next = a->value + a->speed;
                float speed = a->speed;
                a->value = next;
                if ((speed > 0.0f && next >= a->target) || (speed < 0.0f && next <= a->target)) {
                    a->value = a->target;
                    a->done = 1;
                    a->speed = 0.0f;
                }
            }
            p->bendRamping = a->active();
            update = 1;
            pitch += (s32)(a->value * 0x1.555554p+0f);
        }
        if (p->vibrato) {
            Vibrato *l = &p->lfo;
            u32 div = D_00654734;
            update = 1;
            u32 acc = l->acc + l->rate;
            u32 step = acc / div;
            u32 phase = l->phase + step;
            if (phase >= 60) phase -= 60;
            l->phase = phase;
            l->acc = acc - step * div;
            s32 base = 0x40 - ((l->depth + 1) >> 1);
            fine = base + l->wave[phase] * l->depth / 255;
        }
    }
    if (p->pitchChanged) {
        p->pitchChanged = 0;
        update = 1;
    }

    if (update) {
        s32 range = p->bendRange;
        if (p->kind == 1) {
            /* kind 1 folds the raw fine tune into the pitch and ignores vibrato */
            fine = p->fine;
            pitch += (fine - 0x40) * range / 4;
            fine = 0x40;
            range = 1;
        }
        s32 x = pitch + p->transpose - p->root + ((fine - 0x40) * range >> 2);
        s32 shift = 12 - x / 192;
        s32 step = x % 192;
        if (step < 0) {
            shift++;
            step += 192;
        }
        u32 word = min_(0x3FFFu, D_00654738[step] >> shift);
        p->pitchDirty = 1;
        p->pitchWord = word;
    }
}
