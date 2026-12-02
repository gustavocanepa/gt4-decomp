/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/voice_filter.h"

extern VoiceSystem SDDRV__VoiceSystem__master_;

VoiceFilter::VoiceFilter(unsigned long long mask)
{
    system = &SDDRV__VoiceSystem__master_;
    enabledConstraints = 0;
    voiceId = 0;
    excludedFlags = 0;
    requiredFlags = 0;
    ownerCriterion = 0;
    criterion20 = -1;
    criterion24 = -1;
    channelCriterion = -1;
    keyCriterion = -1;
    selectionMask = mask;
}
