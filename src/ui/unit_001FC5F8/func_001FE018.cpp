/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"
#include "movie_stream.h"

extern "C" s32 func_004A7C60(void);
extern "C" s32 func_0054EDA0(void *);
extern "C" s32 func_0054EF30(void *);
extern "C" char *func_0054EF70(void *);
extern "C" void func_0054EFB0(void *);
extern "C" void func_0054F5E0(long long, long long);

extern "C" void func_001FE018(MovieStream *self) {
    if (self->decoder != 0 && self->unkAC == 0) {
        if (func_004A7C60() == 3) {
            if (func_0054EF30(self->decoder) >= 2) func_0054EFB0(self->decoder);
            long long s1 = self->frameCount;
            movie_u128 *v = (movie_u128 *)func_0054EF70(self->decoder);
            if (v != self->latest) {
                self->latest = v;
                if (self->expandAlpha != 0 && v != 0) func_001FDE68(self, v);
                self->repeated = 0;
                self->frameCount = self->frameCount + 1;
            } else {
                self->repeated = 1;
            }
            if (self->latest != 0) {
                if (s1 >= 0) {
                    if (self->unkA8 != 0) {
                        func_0054F5E0(0, -1ULL >> 1);
                    } else {
                        double d = 33366.054310593925;
                        double m1 = (double)s1 * d;
                        double m2 = (double)(s1 + 5) * d;
                        func_0054F5E0((long long)m1, (long long)m2);
                    }
                }
            } else if (func_0054EDA0(self->decoder) != 0 && self->frameCount > 0) {
                func_0054F5E0(0, -1ULL >> 1);
            }
        } else {
            if (self->expandAlpha != 0) {
                movie_u128 *a = self->shown;
                if (a != 0) func_001FDE68(self, a);
            }
        }
        if (self->latest != 0) self->shown = self->latest;
    }
}
