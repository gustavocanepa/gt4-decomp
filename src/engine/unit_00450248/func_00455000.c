#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

f32 func_00454F40(void *position);
extern f32 D_008465E4;
f32 func_00455000(void *position, f32 fparg0) {
    return (D_008465E4 * fparg0) / func_00454F40(position);
}
