#include "conversion_candidate.h"

extern "C" void func_004C8C38(ConversionContext *, void *);

extern "C" void func_004C8BB0(ConversionContext *context, Run *run) {
    if (run) {
        do {
            Entry *entries = run->u.entries;
            Run *next = run->next;
            if (entries) {
                func_004C8C38(context, entries);
            }
            func_004C8C38(context, run);
            run = next;
        } while (run);
    }
}
