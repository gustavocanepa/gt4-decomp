/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;
typedef float f32;

struct Vec { f32 x, y, z, w; };
struct Listener { unsigned char flipx, flipy; short pad; f32 x, y, z; f32 w; };
struct Voice { char pad0[0x3C]; s32 volume; s32 pitch; char pad44[4]; s32 f48; s16 panL; s16 panR; s32 key; };
struct SePlayer { char b[0x20]; };
struct VoiceParam { f32 volume; f32 pitch; f32 f8; };
struct PlayerParam { f32 volume; f32 pitch; };
struct GroupParam { Vec pos; char pad10[0x14]; PlayerParam players[11]; char pad7C[4]; };
struct Info {
    char pad0[4];
    s32 key;
    f32 scale;
    char padC[4];
    Vec pos[3];
    s32 posIndex[3];
    VoiceParam voices[2];
    PlayerParam players[2];
    VoiceParam voice2;
    PlayerParam smooth[3];
    char pad98[8];
    GroupParam groups[4];
    f32 levels[11];
};
struct Group { Listener listener; SePlayer players[11]; f32 level[11]; };
struct Self {
    char pad0[0x14];
    Listener listener0;
    Voice *voices[2];
    char pad30[0x278 - 0x30];
    SePlayer players[2];
    Listener listener2;
    Voice *voice2;
    char pad2D0[0x3F4 - 0x2D0];
    Listener listener1;
    SePlayer smooth[3];
    f32 smoothLevel[3];
    Group groups[4];
};
struct Trigger { s32 id; s32 channel; };

extern "C" f32 RaceCarSound__getMasterVolume(void);
extern "C" f32 func_00391AF0(Vec *, Listener *, f32 *, f32 *, s32);
extern "C" void SePlayer__Play(SePlayer *, s32, s32, s32, f32, f32, f32);
extern "C" void func_00392EB8(void *, s32, f32, f32, f32, f32);
extern f32 RaceCarSound__external_volume_;
extern f32 D_006213E4;
extern signed char D_0088F2C0[];
extern Trigger D_00621418[];

/* Volume helpers shared with func_00392EB8: a gain in [-1, 1] becomes a 31-bit volume. */
static inline s32 clampMax(s32 x, s32 limit) { return limit < x ? limit : x; }
static inline s32 volume(f32 p) {
    if (p < 0.0f) p = -p;
    f32 magnitude = p;
    if (magnitude >= 1.0f) return 0x7FFFFFFE;
    return clampMax((s32)(magnitude * 2147483520.0f), 0x7FFFFFFE);
}
static inline s32 toVolume(f32 gain) { return clampMax(volume(gain), 0x7FFFFFFE); }
/* Hardware voice pan, 14 bits signed. */
static inline s32 pan(f32 f) {
    s32 v = (s32)(f * 16383.0f);
    if (v >= 0x3FFF) return 0x3FFE;
    if (v < -0x3FFF) return -0x3FFF;
    return v;
}
/* Hardware voice pitch, 4.12 fixed point clamped to [0, 0x3FFF]. */
static inline s32 pitch(f32 f) {
    s32 v = (s32)(f * 4096.0f);
    if (v < 0) return 0;
    if (v < 0x4000) return v;
    return 0x3FFF;
}
static inline f32 clamp1(f32 v) { return v < -1.0f ? -1.0f : (1.0f < v ? 1.0f : v); }

/*
 * Car sound mixer, run once per frame (inferred). Positions the three source points of the car
 * (info->pos picked by posIndex) against their listeners to get a gain and a left/right pan per
 * channel; channel 0 drives the two hardware voices and two sound players, channel 2 a third
 * hardware voice, channel 1 three players whose level eases toward the target (up 0.025, down
 * 0.05 per frame). Then each of four extra groups is positioned the same way and its enabled
 * players (D_0088F2C0) are played, the ones from index 3 on with the same smoothing. Last, every
 * trigger whose level reaches the threshold D_006213E4 fires func_00392EB8 on its channel.
 */
extern "C" void func_00392640(Self *self, Info *info) {
    f32 px[3], py[3], atten[3], gain[3];
    f32 amp;
    s32 key = info->key;
    f32 master = RaceCarSound__getMasterVolume() * RaceCarSound__external_volume_;
    f32 scale = master * info->scale;
    Vec *pos = info->pos;
    s32 src0 = info->posIndex[0], src1 = info->posIndex[1], src2 = info->posIndex[2];
    atten[0] = func_00391AF0(&pos[src0], &self->listener0, &px[0], &py[0], 0);
    atten[1] = func_00391AF0(&pos[src1], &self->listener1, &px[1], &py[1], 2);
    atten[2] = func_00391AF0(&pos[src2], &self->listener2, &px[2], &py[2], 1);
    for (int i = 0; i < 3; i++) gain[i] = clamp1(atten[i] * scale);
    f32 chanGain = gain[0], chanX = px[0], chanY = py[0];
    for (int i = 0; i < 2; i++) {
        const VoiceParam &param = info->voices[i];
        amp = chanGain * param.volume;
        s32 vol = toVolume(amp);
        Voice *v = self->voices[i];
        s32 l = pan(chanX * amp);
        s32 r = pan(chanY * amp);
        v->panL = l;
        v->panR = r;
        v->pitch = pitch(param.pitch);
        v->f48 = (s16)(s32)param.f8;
        v->volume = vol;
        v->key = key;
    }
    for (int i = 0; i < 2; i++) {
        const PlayerParam &param = info->players[i];
        SePlayer &player = self->players[i];
        amp = chanGain * param.volume;
        SePlayer__Play(&player, toVolume(amp), key, 0x40, chanX * amp, chanY * amp, param.pitch);
    }
    chanGain = gain[2]; chanX = px[2]; chanY = py[2];
    {
        const VoiceParam &param = info->voice2;
        amp = chanGain * param.volume;
        s32 vol = toVolume(amp);
        Voice *v = self->voice2;
        s32 l = pan(chanX * amp);
        s32 r = pan(chanY * amp);
        v->panL = l;
        v->panR = r;
        v->pitch = pitch(param.pitch);
        v->f48 = (s16)(s32)param.f8;
        v->volume = vol;
        v->key = key;
    }
    chanGain = gain[1]; chanX = px[1]; chanY = py[1];
    for (int i = 0; i < 3; i++) {
        const PlayerParam &param = info->smooth[i];
        SePlayer &player = self->smooth[i];
        f32 &level = self->smoothLevel[i];
        f32 target = chanGain * param.volume;
        if (level < target) level += 0.025f;
        else level -= 0.05f;
        if (level < target) level = target;
        amp = level;
        SePlayer__Play(&player, toVolume(amp), key, 0x40, chanX * level, chanY * level, param.pitch);
    }
    const signed char *flags = D_0088F2C0;
    for (int n = 0; n < 4; n++) {
        f32 groupX, groupY;
        GroupParam &groupParam = info->groups[n];
        f32 groupGain = clamp1(func_00391AF0(&groupParam.pos, &self->groups[n].listener, &groupX, &groupY, 2) * scale) * master;
        for (int j = 0; j < 11; j++) {
            if (!flags[j]) continue;
            const PlayerParam &param = groupParam.players[j];
            SePlayer &player = self->groups[n].players[j];
            if ((unsigned)j >= 3) {
                f32 &level = self->groups[n].level[j];
                f32 target = groupGain * param.volume;
                if (level < target) level += 0.025f;
                else level -= 0.05f;
                if (level < target) level = target;
                amp = level;
            } else {
                amp = groupGain * param.volume;
            }
            SePlayer__Play(&player, toVolume(amp), key, 0x40, groupX * amp, groupY * amp, param.pitch);
        }
    }
    for (int i = 0; i < 11; i++) {
        f32 level = info->levels[i];
        Trigger *t = &D_00621418[i];
        s32 c = t->channel;
        chanGain = gain[c]; chanX = px[c]; chanY = py[c];
        s32 fire = D_006213E4 <= level;
        if (fire) func_00392EB8(self, t->id, level, chanGain, chanX, chanY);
    }
}
