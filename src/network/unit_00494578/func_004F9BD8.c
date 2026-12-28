/* compiler: ee-gcc2.96-nsa-nosib */
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

typedef struct Q Q;
void func_004F8988(Q *,s32,s32,s32,char *);                         /* extern */
void func_004F9CE8(void *);                         /* extern */

void func_004F9BD8(void *arg0,s32 id,s32 owner,s32 layout,char *data) {
    func_004F8988((Q *)((char *)arg0 + 0xCD8),id,owner,layout,data);
    func_004F9CE8(arg0);
}
