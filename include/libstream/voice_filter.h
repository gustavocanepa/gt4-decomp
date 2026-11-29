#ifndef GT4_LIBSTREAM_VOICE_FILTER_H
#define GT4_LIBSTREAM_VOICE_FILTER_H

struct VoiceSystem;

// Provisional layout used by the voice scan at 0x0055C9A0.
struct VoiceFilter {
    VoiceFilter(unsigned long long mask);

    VoiceSystem *system;
    int unknown04;
    unsigned long long selectionMask;
    int voiceId;
    int excludedFlags;
    int requiredFlags;
    int ownerCriterion;
    int criterion20;
    int criterion24;
    int channelCriterion;
    int keyCriterion;
    int enabledConstraints;
};

#endif
