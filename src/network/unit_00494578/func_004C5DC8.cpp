/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_candidate.h"
extern "C" void *func_004C4070(void *, const void *, unsigned) throw();
extern "C" int func_004C5EC0(ConversionContext *, unsigned short *, unsigned *, Candidate **, CandidateRecord *);

extern "C" int func_004C5DC8(void *context, unsigned short *a1, unsigned *a2, CandidateRecord **out, CandidateRecord *last) {
    ConversionContext *a0 = (ConversionContext *)context;
    Candidate *head = 0;
    /* The fifth argument is consumed by 004C5EC0 (a 0x1C-byte record copied into a node). */
    int n = func_004C5EC0(a0, a1, a2, &head, last);
    if (n >= 0) {
        Candidate *p = head;
        n = 0;
        if (p != 0) {
            do {
                p = p->next;
                n++;
            } while (p != 0);
        }
        CandidateRecord *buf = (CandidateRecord *)func_004C8C20(a0, n * sizeof(CandidateRecord));
        *out = buf;
        if (buf == 0) {
            func_004C8B50(a0, head);
            return 0x8000030A;
        }
        CandidateRecord *dst = buf;
        p = head;
        if (p != 0) {
            do {
                func_004C4070(dst, p, sizeof(CandidateRecord));
                dst++;
                p = p->next;
            } while (p != 0);
        }
    }
    func_004C8B50(a0, head);
    return n;
}
