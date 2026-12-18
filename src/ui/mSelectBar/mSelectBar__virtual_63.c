#define GT4_DECLS
#include "gt4/mWidget.h"
#include "types.h"
#include "gt4/mSelectBar.h"
void *memcpy(void *, const void *, unsigned int);

s32 ui__readWordAt0xA4_00206868(void *);                          /* extern */
s32 mSceneViewFace__noOp();                            /* extern */

void mSelectBar__virtual_63(struct mSelectBar *arg0) {
    s32 temp_v0;

    mSceneViewFace__noOp();
    temp_v0 = ui__readWordAt0xA4_00206868(arg0);
    if (temp_v0 != 0) {
        arg0->unkE4 = mWidget__getWindowW(temp_v0);
        arg0->unkE8 = mWidget__getWindowH(temp_v0);
    }
}
