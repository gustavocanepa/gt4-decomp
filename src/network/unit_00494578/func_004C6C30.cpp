#include "conversion_candidate.h"

extern "C" Candidate *func_004C6C30(Candidate *arg0, short *arg1, int *arg2) {
    Candidate *n = arg0->next;
    short bestRank = arg0->rank;
    int bestLength = arg0->length;
    while (n != 0) {
        int lv = n->length;
        short k = n->rank;
        if (bestLength < lv || (bestLength == lv && bestRank < k)) {
            bestRank = k;
            bestLength = lv;
            arg0 = n;
        }
        n = n->next;
    }
    *arg1 = bestRank;
    *arg2 = bestLength;
    return arg0;
}
