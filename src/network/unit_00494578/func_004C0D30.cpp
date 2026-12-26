#include "conversion_candidate.h"

extern "C" int func_004C1B28(ConversionContext *context, int mode, unsigned short *text, unsigned *allowed, Run **runs);

extern "C" int func_004C0D30(ConversionContext *context, unsigned short *text, unsigned *allowed, Run **runs) {
    return func_004C1B28(context, 1, text, allowed, runs);
}
