#include "conversion_candidate.h"

void *func_004C4070(void *, const void *, unsigned);
int func_004C5EC0(ConversionContext *, unsigned short *, unsigned *, struct Candidate **, struct CandidateRecord *);

int func_004C5D48(void *context, unsigned short *text, unsigned *filter, void *out)
{
    ConversionContext *ctx = context;
    struct Candidate *head = 0;
    int result = func_004C5EC0(ctx, text, filter, &head, 0);
    if (result < 0) {
        func_004C8B50(ctx, head);
        return result;
    }
    func_004C4070(out, head, sizeof(struct CandidateRecord));
    func_004C8B50(ctx, head);
    return 1;
}
