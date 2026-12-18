#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char D_00693A60[];
void mLoggerFace__construct(s32);
void mWidgetHandle__initRetained(s32, s32 *);
s32 adhoc__allocateAligned(s32, s32, void *);
void mLoggerFace__allocateHandle(s32 arg0) {
    s32 sp[4];
    s32 temp_v0;
    temp_v0 = adhoc__allocateAligned(0xB0, 4, D_00693A60);
    mLoggerFace__construct(temp_v0);
    sp[0] = temp_v0;
    mWidgetHandle__initRetained(arg0, sp);
}
