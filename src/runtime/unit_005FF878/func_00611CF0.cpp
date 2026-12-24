/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Sequencer note-on for one track. Looks up the track at self->tracks[index]; does nothing if it
 * has no program, zero volume or b3, or is muted, or if the note is below the program's base key.
 * A program with toneCount 0xFF is a drum map: the single tone at (note - baseKey) is played if the
 * note does not exceed maxKey. Otherwise tones 0..toneCount are scanned for one whose key range
 * holds the note; bit 0x80 of toneCount means every matching tone is played instead of only the
 * first. For each tone played, a free voice of this owner is taken (VoiceFilter on self->id), set
 * up from the track (volume, b3, left/right volume, b4, pan/b6 effects, b7) and the tone, and started
 * through func_0055A8B0. Stops if the bank reports a tone address above 0x1FFFFF or no voice is
 * free.
 */
#include "libstream/voice_filter.h"

typedef unsigned char u8;

struct Tone {
    u8 keyLow, keyHigh, c, d, flags;
    char pad5[8];
    u8 volume;
    char padE[2];
};

struct Program {
    u8 toneCount;
    char pad1[5];
    u8 baseKey;
    u8 maxKey;
};

struct Track {
    signed char b0, b1, volume, b3;
    signed char b4, pan, b6, b7;
    signed char b8, muted;
    char padA[2];
    int volL, volR;
    Program *prog;
    Tone *tones;
};

struct Voice {
    char pad0[0x1F];
    u8 dirty, envDirty;
    char pad21[4];
    u8 b25;
    char pad26[10];
    int f30, f34;
    char pad38[8];
    int f40;
    char pad44[0x14];
    int f58, f5C;
    char pad60[4];
    short volL, volR;
    char pad68[4];
    int f6C, f70;
    char pad74[0x14];
    int f88;

    void setF58(int x) { f58 = x; dirty = 1; }
    void setF5C(int x) { f5C = x; dirty = 1; }
    void setVolume(int l, int r) { volL = l; volR = r; dirty = 1; }
    void setF6C(int x) { f6C = x; dirty = 1; }
    void setF70(int x) { f70 = x; dirty = 1; }
    void setB25(int on) { b25 = on; }
    void setF88(int x) { f88 = x; envDirty = 1; }
};

struct Owner {
    char pad0[8];
    unsigned long long id;
    char pad10[0x14];
    int f24;
    char pad28[8];
    void *bank;
    char pad34[0x34];
    Track tracks[1];
};

extern "C" unsigned int func_005599D0(void *bank, Tone *tone);
extern "C" void func_0055A8B0(Owner *, Voice *, int, int, int, Program *, Tone *);
extern "C" Voice *func_0055D1C0(VoiceFilter *filter);
extern "C" void func_0055D5F0(Voice *, int);
extern "C" void func_0055D630(Voice *, int);

extern "C" void func_00611CF0(Owner *self, int index, int note, int arg3)
{
    Track *t = &self->tracks[index];
    int multi = 0;
    Program *prog = t->prog;
    Tone *tone = t->tones;
    int first, last;

    if (!prog) return;
    if (!t->volume) return;
    if (!t->b3) return;
    if (t->muted) return;
    int delta = note - prog->baseKey;
    if (delta < 0) return;
    if (prog->toneCount == 0xFF) {
        if (prog->maxKey < note) return;
        last = delta;
        first = last;
    } else {
        first = 0;
        if (prog->toneCount & 0x80) {
            multi = 1;
            last = prog->toneCount - 0x80;
        } else {
            last = prog->toneCount;
        }
    }
    tone += first;
    for (int i = first; i <= last; i++, tone++) {
        if ((note < tone->keyLow || tone->keyHigh < note) && prog->toneCount != 0xFF) continue;
        if (func_005599D0(self->bank, tone) > 0x1FFFFF) return;
        VoiceFilter filter(self->id);
        Voice *voice = func_0055D1C0(&filter);
        if (!voice) return;
        voice->f30 = 1;
        voice->f40 = 0;
        voice->f34 = 0;
        voice->setF58(t->volume);
        voice->setF5C(t->b3);
        voice->setVolume(t->volL, t->volR);
        voice->setF6C(tone->volume);
        voice->setF70(t->b4);
        if ((tone->flags & 0x80) || t->b8 || self->f24)
            voice->setB25(1);
        if ((tone->flags & 0x20) || t->pan || t->b6) {
            func_0055D630(voice, t->pan);
            func_0055D5F0(voice, t->b6);
        }
        voice->setF88(t->b7);
        func_0055A8B0(self, voice, index, note, arg3, prog, tone);
        if (!multi) return;
    }
}
