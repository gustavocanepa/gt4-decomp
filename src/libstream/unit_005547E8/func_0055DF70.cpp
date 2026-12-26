/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Field and packet names are inferred from EE-side data flow; the IOP-side contract is unverified. */
/* SPU2 packet builder: updates every voice under the sound lock, then for each of the two
 * cores gathers the per-voice dirty state into a CorePacket, commits the core masks and the
 * master volume / effect settings, and hands a copy of the whole packet to func_0055E6D0.
 * Layout is provisional; field names follow the SPU2 register each value feeds. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;

struct Lock;
extern Lock D_00655340;
extern "C" void func_00576100(Lock *);
extern "C" void func_00576140(Lock *);
extern "C" void func_0055E6D0(const void *);

struct Voice {
    u8 pad00[0x1E];
    u8 hold;          /* 0x1E */
    u8 pad1F[6];
    u8 dry;           /* 0x25 */
    u8 reverb;        /* 0x26 */
    u8 keyOff;        /* 0x27 */
    u8 noise;         /* 0x28 */
    u8 restart;       /* 0x29 */
    u8 addrDirty;     /* 0x2A */
    u8 levelsDirty;   /* 0x2B */
    u8 pitchDirty;    /* 0x2C */
    u8 f2DDirty;      /* 0x2D */
    u8 f2EDirty;      /* 0x2E */
    u8 pad2F[0x74 - 0x2F];
    int pitchScale;   /* 0x74 */
    u8 pad78[0x8C - 0x78];
    int addr;         /* 0x8C */
    u16 pitch;        /* 0x90 */
    u16 f92;          /* 0x92 */
    u16 f94;          /* 0x94 */
    u16 levelL;       /* 0x96 */
    u16 levelR;       /* 0x98 */
    u8 pad9A[0xE0 - 0x9A];
};

struct Bytes4 { u8 b[4]; };

struct EffectParam {
    u8 mode;
    u8 pad1[3];
    u8 depth;
    u8 pad5[3];
    u8 delay;
    u8 pad9[3];
    Bytes4 feedback;
    u16 volL;
    u16 volR;
    int addr;
};

struct Volume {
    u16 left;
    u16 right;
};

struct EffectCtl {
    int changed;
    EffectParam param;
};

struct VolumeCtl {
    int changed;
    Volume volume;
};

struct CoreCtl {
    EffectCtl effect;
    VolumeCtl volume;
};

template <class T> static inline T take(T &value)
{
    T old = value;
    value = 0;
    return old;
}

struct VoiceParam {
    u16 mask;
    s16 pitch;
    u16 levelL;
    u16 levelR;
    int addr;
    u16 f0C;
    u16 f0E;
};

struct EffectOut {
    u8 changed;
    u8 mode;
    u8 depth;
    u8 delay;
    Bytes4 feedback;
    u16 volL;
    u16 volR;
    int addr;

    void set(const EffectParam &p)
    {
        mode = p.mode;
        depth = p.depth;
        feedback = p.feedback;
        delay = p.delay;
        volL = p.volL;
        volR = p.volR;
        if (p.addr >= 0) addr = p.addr;
    }
    void update(EffectCtl &ctl)
    {
        changed = take(ctl.changed);
        if (changed) set(ctl.param);
    }
};

struct CorePacket {
    int flags;
    int voiceMask;
    VoiceParam voice[24];
    Volume volume;
    int pad18C[3];
    int pitchModMask;
    int reverbMask;
    int pad1A0;
    int dryLeftMask;
    int pad1A8;
    int dryRightMask;
    int pad1B0;
    int noiseMask;
    int keyOffMask;
    int pad1BC;
    EffectOut effect;

    void setVolume(const Volume &v)
    {
        volume.left = v.left & 0x7FFF;
        volume.right = v.right & 0x7FFF;
    }

    void commit(int voices, int pitchMod, int reverb, int dryLeft, int dryRight, int noise, int keyOff, VolumeCtl &vol)
    {
        voiceMask = voices;
        int f = flags;
        if (pitchModMask != pitchMod) {
            pitchModMask = pitchMod;
            f |= 0x10;
        }
        if (reverbMask != reverb) {
            reverbMask = reverb;
            f |= 0x20;
        }
        if (dryLeftMask != dryLeft) {
            dryLeftMask = dryLeft;
            f |= 0x80;
        }
        if (dryRightMask != dryRight) {
            dryRightMask = dryRight;
            f |= 0x200;
        }
        noiseMask = noise;
        keyOffMask = keyOff;
        if (noise) f |= 0x800;
        if (keyOff) f |= 0x1000;
        if (take(vol.changed)) {
            f |= 1;
            setVolume(vol.volume);
        }
        flags = f;
    }
};

struct Packet {
    CorePacket core[2];
    u8 tail[0x18];
};

struct SoundManager {
    int state;
    CoreCtl ctl[2];
    u8 slots[0xA8 - 0x4C];
    Voice voices[48];
    u8 pad2AA8[8];
    Packet packet;
};

extern "C" void func_0055D890(Voice *);

extern "C" void func_0055DF70(SoundManager *self)
{
    for (int i = 0; i < 46; i++) {
        func_00576100(&D_00655340);
        func_0055D890(&self->voices[i]);
        func_00576140(&D_00655340);
    }

    int n = 0;
    for (int c = 0; c < 2; c++) {
        func_00576100(&D_00655340);
        CorePacket &pkt = self->packet.core[c];
        CoreCtl &ctl = self->ctl[c];
        int pitchModMask = 0; /* pitch modulation is never enabled here */
        int reverbMask = 0;
        int dryLeftMask = 0;
        int dryRightMask = 0;
        int keyOffMask = 0;
        int noiseMask = 0;
        int voiceMask = 0;
        int bit = 1;
        for (int v = 0; v < 24; v++, n++) {
            Voice *voice = &self->voices[n];
            VoiceParam &out = pkt.voice[v];
            int mask = 0;
            if (voice->reverb) reverbMask |= bit;
            if (voice->dry) {
                dryLeftMask |= bit;
                dryRightMask |= bit;
            }
            if (voice->keyOff) {
                voice->keyOff = 0;
                keyOffMask |= bit;
            }
            if (voice->noise) {
                voice->noise = 0;
                noiseMask |= bit;
                mask = 0x40;
            }
            if (voice->restart) {
                voice->restart = 0;
                voice->keyOff = 1;
            }
            if (voice->pitchDirty) {
                voice->pitchDirty = 0;
                int pitch = 0;
                if (!voice->hold) pitch = (voice->pitch * voice->pitchScale) >> 12;
                out.pitch = pitch;
                mask |= 1;
            }
            if (voice->levelsDirty) {
                mask |= 6;
                voice->levelsDirty = 0;
                out.levelL = voice->levelL & 0x7FFF;
                out.levelR = voice->levelR & 0x7FFF;
            }
            if (voice->addrDirty) {
                mask |= 8;
                voice->addrDirty = 0;
                out.addr = voice->addr;
            }
            if (voice->f2DDirty) {
                mask |= 0x10;
                voice->f2DDirty = 0;
                out.f0C = voice->f92;
            }
            if (voice->f2EDirty) {
                mask |= 0x20;
                voice->f2EDirty = 0;
                out.f0E = voice->f94;
            }
            out.mask = mask;
            if (mask) voiceMask |= bit;
            bit <<= 1;
        }
        pkt.commit(voiceMask, pitchModMask, reverbMask, dryLeftMask, dryRightMask, noiseMask, keyOffMask, ctl.volume);
        pkt.effect.update(ctl.effect);
        func_00576140(&D_00655340);
    }

    Packet copy = self->packet;
    self->packet.core[0].flags = 0;
    self->packet.core[1].flags = 0;
    func_0055E6D0(&copy);
}
