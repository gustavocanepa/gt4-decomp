#include "conversion_candidate.h"

extern "C" void func_004C8C38(ConversionContext *, void *);

extern "C" void func_004C8B50(ConversionContext *context, Candidate *candidate) {
    if (candidate) {
        do {
            Entry *second = candidate->second;
            if (second) {
                func_004C8C38(context, second);
            }
            Candidate *next = candidate->next;
            func_004C8C38(context, candidate);
            candidate = next;
        } while (candidate);
    }
}
