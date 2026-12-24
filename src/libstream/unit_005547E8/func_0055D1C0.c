#include "types.h"

struct VoiceSystemListView;
struct VoiceListEntry;
struct Filter { struct VoiceSystemListView *system; char pad4[4]; u64 mask; };
struct VoiceListEntry *func_0055C758(void *, u64);
void *func_0055D148(void *, int);

void *func_0055D1C0(void *obj)
{
    struct Filter *f = obj;
    void *voice = func_0055C758(f->system, f->mask);
    if (!voice)
        voice = func_0055D148(f, 1);
    return voice;
}
