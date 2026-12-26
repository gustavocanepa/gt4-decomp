#include "conversion_candidate.h"


extern "C" void func_004C8BB0(ConversionContext *context, Run *run) {
    if (run) {
        do {
            void *entries = run->data;
            Run *next = run->next;
            if (entries) {
                func_004C8C38(context, entries);
            }
            func_004C8C38(context, run);
            run = next;
        } while (run);
    }
}
