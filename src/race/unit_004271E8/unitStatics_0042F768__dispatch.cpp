typedef int s32;
extern char D_00845C28[];
extern char D_00845C30[];
extern char D_00845C38[];
extern char D_006A5138[];
extern char D_006A5180[];
extern char D_006A51F8[];
extern "C" void libstream__writeWordPairAt0x4And0x0_0057B198(void *, void *, s32);

extern "C" void unitStatics_0042F768__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 1) libstream__writeWordPairAt0x4And0x0_0057B198(D_00845C28, D_006A5138, 5);
    if (priority == 0xFFFF && initialize == 1) libstream__writeWordPairAt0x4And0x0_0057B198(D_00845C30, D_006A5180, 5);
    if (priority == 0xFFFF && initialize == 1) libstream__writeWordPairAt0x4And0x0_0057B198(D_00845C38, D_006A51F8, 8);
}
