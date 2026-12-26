/* compiler: ee-gcc2.96-nsa-nosib */
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void func_00565B88(void *, void (*)(void *), void *);       /* extern */

void func_00556610(void *);
extern char D_006550F8[];
void func_005565B0(void *arg0) {
    func_00565B88(D_006550F8, func_00556610, arg0);
}
