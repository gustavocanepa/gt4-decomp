/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef long long s64;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long long u64;
struct VoiceSystem;
struct Voice { char unknown00[0xE0]; };
struct VoiceFilter_0055B898 {
    VoiceSystem *system;
    s32 unknown04;
    u64 selectionMask;
    s32 unknown10;
    s32 unknown14;
    s32 unknown18;
    s32 unknown1C;
    s32 unknown20;
    s32 unknown24;
    s32 channelCriterion;
    s32 unknown2C;
    s32 enabledConstraints;
};
struct InterruptSection { s32 depth; s32 previouslyEnabled; };
struct StreamCursor {
    u8 *position;
    u8 get() { return *position++; }
};
// Partial owner and channel views. Named fields reflect observed offsets and use;
// all intervening regions remain unknown.
struct ChannelRecord {
    char unknown00[7];
    u8 channelValue;
    char unknown08[1];
    s8 playbackEnabled;
    char unknown0A[0x0A];
    s32 active;
    char unknown18[4];
};
struct StreamOwner {
    char unknown00[0x28];
    u64 selectionMask;
    s32 unknown30;
    s32 channel;
    char unknown38[0x20];
    StreamCursor stream;
    char unknown5C[0x0C];
    ChannelRecord channels[16];
};
extern InterruptSection D_00655340;
extern "C" void func_00576100(InterruptSection *section);
extern "C" void func_00576140(InterruptSection *section);
extern "C" void __11VoiceFilterUx(VoiceFilter_0055B898 *filter, u64 selectionMask);
extern "C" void func_0055C9A0(VoiceSystem *system, VoiceFilter_0055B898 *filter,
                               void (*callback)(Voice *voice, s32 payload), s32 payload,
                               void (*postCallback)(s32 payload));
extern "C" void func_0055CFD8(Voice *voice, s32 payload);
extern "C" void func_0055B898(StreamOwner *self) {
    s32 channel = self->channel & 0xF;
    u8 pendingValue = self->stream.get();
    self->channels[channel].channelValue = pendingValue;
    VoiceFilter_0055B898 filter;
    __11VoiceFilterUx(&filter, self->selectionMask);
    filter.channelCriterion = channel;
    filter.enabledConstraints |= 0x40;
    func_00576100(&D_00655340);
    func_0055C9A0(filter.system, &filter, func_0055CFD8, pendingValue, 0);
    func_00576140(&D_00655340);
}
