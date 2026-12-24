/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/voice_filter.h"

struct Voice;
struct InterruptSection;

struct NoteOffOwner {
    char unknown00[0x30];
    int voiceOwnerCriterion;
};

extern InterruptSection D_00655340;

extern "C" void func_00576100(InterruptSection *section);
extern "C" void func_00576140(InterruptSection *section);
extern "C" void *func_0055D148(void *filter, int filtered);
extern "C" void func_0055D688(Voice *voice, int flag);
extern "C" void func_0055CF28(Voice *voice, int payload);
extern "C" void func_0055C9A0(VoiceSystem *system, VoiceFilter *filter,
                               void (*visit)(Voice *, int), int payload,
                               void (*finish)(int));

enum VoiceConstraint {
    MatchOwner = 0x08,
    MatchChannel = 0x40,
    MatchKey = 0x80
};

extern "C" void func_0055AA28(NoteOffOwner *self, unsigned long long selectionMask,
                              int channel, int key, int selectOne)
{
    VoiceFilter filter(selectionMask);

    filter.ownerCriterion = self->voiceOwnerCriterion;
    filter.channelCriterion = channel;
    filter.keyCriterion = key;
    filter.enabledConstraints |= MatchOwner | MatchChannel | MatchKey;

    func_00576100(&D_00655340);

    if (selectOne) {
        Voice *voice = (Voice *)func_0055D148(&filter, 0);
        if (voice)
            func_0055D688(voice, 0);
    } else {
        func_0055C9A0(filter.system, &filter, func_0055CF28, 0, 0);
    }

    func_00576140(&D_00655340);
}
