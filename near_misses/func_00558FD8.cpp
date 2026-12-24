/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 4 of 213 instructions differ. Not part of the build. */
/* Natural form; all registers match. In both inlined apply() copies the original loads the
 * slot level (lw 0x10) before the voice's 0x2C flag store, and here the store comes first.
 * Storing the flag after the level read gives the original's order, but v0/v1 then swap
 * through apply (16 differ). See attempts.jsonl. */
/* Two-voice player: clamps the player's level to at least 200 and finds the range table
   entry containing it (slot 0 only) or the gap between two entries (slots 0 and 1 straddle it).
   If the new ranges cross the previous ones, the two slots swap ranges so each keeps its voice.
   Then per slot: an unchanged range with a live voice gets its levels recomputed (clamped) and its
   voice parameters refreshed; otherwise the old voice is released and, if the slot has a range,
   levels are computed afresh and a new voice is found, set up, refreshed and started. */
#include "libstream/voice_filter.h"

typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned char u8;

struct InterruptSection;
struct Player;
struct Slot;

struct Voice {
    char pad00[0x10];
    Player *owner;
    char pad14[0x1F - 0x14];
    u8 dirty;
    char pad20[0x25 - 0x20];
    u8 b25;
    char pad26[0x2A - 0x26];
    u8 pitchDirty;
    char pad2B;
    u8 b2C, b2D, b2E;
    char pad2F;
    s32 f30, f34;
    char pad38[4];
    s32 f3C;
    char pad40[4];
    s32 slot;
    char pad48[0x64 - 0x48];
    s16 volL, volR;
    char pad68[0x74 - 0x68];
    s32 f74;
    char pad78[0x8C - 0x78];
    s32 f8C;
    s16 level;
    s16 h92, h94;

    void setLevel(s32 l) { level = l; }
    void setVolume(s32 l, s32 r) { volL = l; volR = r; dirty = 1; }
    void setPitch(s32 x) { f8C = x; pitchDirty = 1; }
    void setH92(s32 x) { h92 = x; b2D = 1; }
    void setH94(s32 x) { h94 = x; b2E = 1; }
    void setB25(s32 on) { b25 = on; }

};

struct Range {
    s16 x0;
    s16 lo;
    s16 hi;
    s16 scale;
    s32 x8;
    u32 xC;
};

struct Slot {
    Voice *voice;
    s32 range;
    s32 prevRange;
    s16 x;
    s16 y;
    s32 level;
    s32 x14;
};

struct Player;
extern InterruptSection D_00655340;
extern const unsigned long long D_006C8BD0;

extern "C" void func_00576100(InterruptSection *section);
extern "C" void func_00576140(InterruptSection *section);
extern "C" void func_00558DB0(Player *p, s32 slot, s32 level, s32 clamp);
extern "C" void func_00558E28(Player *p, s32 slot, s32 level, s32 clamp);
extern "C" Voice *func_0055D0B0(VoiceFilter *filter, s32 key);
extern "C" void func_0055D688(Voice *voice, s32 flag);
extern "C" void func_0055D6D0(Voice *voice);

struct Player {
    Slot slots[2];
    Range *ranges;
    s32 count;
    s32 x38;
    s32 key;
    s32 x40;
    s32 x44;
    s32 level;
    s16 scaleX;
    s16 scaleY;
    s32 muted;
    void setLevels(s32 i, s32 level, s32 clamp) {
        func_00558DB0(this, i, level, clamp);
        func_00558E28(this, i, level, clamp);
    }

    void update(s32 i, s32 level) {
        Slot &s = slots[i];
        Voice *voice = s.voice;
        if (s.range == s.prevRange && voice != 0) {
            if (s.range >= 0) {
                setLevels(i, level, 1);
                apply(i);
            }
        } else {
            if (voice != 0) {
                func_0055D688(voice, 0);
                s.voice = 0;
            }
            if (s.range >= 0) {
                setLevels(i, level, 0);
                s.x14 = ranges[s.range].xC >> 3;
                start(i);
            }
            s.prevRange = s.range;
        }
    }

    void start(s32 i) {
        Slot &s = slots[i];
        VoiceFilter filter(D_006C8BD0);
        func_00576100(&D_00655340);
        Voice *v = func_0055D0B0(&filter, key);
        func_00576140(&D_00655340);
        s.voice = v;
        if (v != 0) {
            v->owner = this;
            v->f30 = 4;
            v->f3C = x38;
            v->slot = i;
            v->setH92(3);
            v->setH94(10);
            v->setPitch(s.x14 << 3);
            apply(i);
            func_0055D6D0(v);
        }
    }

    void apply(s32 i) {
        Slot &s = slots[i];
        Voice *v = s.voice;
        if (v != 0) {
            v->b2C = 1;
            v->setLevel(s.level);
            v->f74 = x40;
            v->setVolume(s.x, s.y);
            v->f34 = key;
            v->setB25(muted ^ 1);
        }
    }
};

extern "C" void func_00558FD8(Player *self) {
    s32 i;
    s32 level = self->level;
    if (level < 200) level = 200;

    s32 count = self->count;
    Range *r = self->ranges;
    Range *prev = 0;
    for (i = 0; i < count; i++, r++) {
        if (level >= r->lo && level <= r->hi) {
            self->slots[0].range = i;
            self->slots[1].range = -1;
            break;
        }
        if (prev != 0 && prev->hi < level && level < r->lo) {
            self->slots[1].range = i;
            self->slots[0].range = i - 1;
            break;
        }
        prev = r;
    }

    if (self->slots[0].range == self->slots[1].prevRange || self->slots[1].range == self->slots[0].prevRange) {
        s32 t = self->slots[0].range;
        self->slots[0].range = self->slots[1].range;
        self->slots[1].range = t;
    }

    for (i = 0; i < 2; i++) {
        self->update(i, level);
    }
}
