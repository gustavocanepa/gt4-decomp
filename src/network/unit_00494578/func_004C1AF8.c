#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

#include "conversion_candidate.h"

s32 func_004C1AF8(struct Run *arg0) {
    s32 var_v1;
    u16 temp_v0;
    struct Run *var_a0;

    var_a0 = arg0;
    var_v1 = 0;
    if (var_a0 != NULL) {
        do {
            temp_v0 = var_a0->count;
            var_a0 = var_a0->next;
            var_v1 += temp_v0;
        } while (var_a0 != NULL);
    }
    return var_v1;
}
