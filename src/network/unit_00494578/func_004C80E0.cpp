/* Finds the dictionary words the text starts with and adds them to the scored list. `allowed` limits
 * the position codes, and so does `prefix` when there is one. A 0x11xx error of the lookup counts as
 * nothing found. Returns 0 or a negative error. */
#include "conversion_candidate.h"

extern "C" void func_004C9428(unsigned *, unsigned *, unsigned *);
extern "C" int func_004C80E0(ConversionContext *context, Candidate **list, unsigned short *text, Prefix *prefix, unsigned *allowed) {
    unsigned both[10];
    Run *run = 0;
    func_004C9428(both, allowed, prefix ? prefix->allowed : 0);
    int rc = func_004C0D60(context, text, both, &run);
    if (rc < 0) {
        func_004C8BB0(context, run);
        return (rc & 0x7F00) == 0x1100 ? 0 : rc;
    }
    if (rc == 0 || run == 0) {
        func_004C8BB0(context, run);
        return 0;
    }
    rc = func_004C81D8(context, list, run->count, (Entry *)run->data, prefix);
    if (rc < 0) {
        func_004C8BB0(context, run);
        return rc;
    }
    func_004C8BB0(context, run);
    return 0;
}
