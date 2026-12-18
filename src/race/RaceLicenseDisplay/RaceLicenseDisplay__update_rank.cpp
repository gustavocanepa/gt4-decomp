#include "types.h"

extern "C" void RaceRankDisplay__setRank(char *arg0, s32 arg1, s32 arg2);
extern "C" void RaceRankDisplay__adjustArg0By0x24ToAutomaticFader_update(char *arg0, float arg1);

extern "C" void RaceLicenseDisplay__update_rank(char *arg0, char *arg1, float fparg0) {
    s32 var_s1 = 0;
    char *s2 = arg0 + 0x1398;
    char *a = *(char **)(arg1 + 0x60);
    char *b = *(char **)(a + 0x8);
    char *c = *(char **)b;
    char *d = *(char **)(c + 0x18);

    if (*(u8 *)s2 != 0) {
        var_s1 = *(s32 *)(arg0 + 0x437C) != 0;
    }
    s32 temp_s1 = var_s1 & 0xFF;

    RaceRankDisplay__setRank(s2, *(signed char *)(d + 0x5B3), 1);

    s32 *w = (s32 *)s2;
    *w = (*w & ~0xFF) | temp_s1;

    RaceRankDisplay__adjustArg0By0x24ToAutomaticFader_update(s2, fparg0);

    s32 *w2 = (s32 *)(arg0 + 0x1668);
    *w2 = (*w2 & ~0xFF) | temp_s1;
}
