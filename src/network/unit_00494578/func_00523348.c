/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Polls the device list until one entry reports status bits 3 (ready), with a timeout of
   0x17318 timer units; returns 0 and records the id in D_0064B450, or 0xC350 on failure.
   Single exit through a result variable, set to the failure code before the count test. */
typedef int s32;
typedef unsigned int u32;

extern char D_00863EC0[];
extern char D_00863F00[];
extern s32 D_00863E40[];
extern s32 D_0064B450;

s32 func_0056F4D8(void *, void *, void *, s32);
s32 func_0056F568(void *, void *, s32, s32, void *, s32);
void func_0053A860(void *);
s32 func_0053A890(void *, u32 *);
void func_0053A998(s32);

s32 func_00523348(void)
{
    char timer[16];
    u32 status;
    u32 elapsed = 0;
    s32 found = 0;
    s32 n;
    s32 i;
    s32 ret;

    n = func_0056F4D8(D_00863EC0, D_00863F00, D_00863E40, 0x20);
    ret = 0xC350;
    if (n > 0) {
        func_0053A860(timer);
again:
        for (i = 0; i < n; i++) {
            s32 id = D_00863E40[i];
            if (func_0056F568(D_00863EC0, D_00863F00, id, 8, &status, 4))
                return 0xC350;
            if ((status & 3) == 3) {
                found = 1;
                D_0064B450 = id;
                break;
            }
        }
        if (found)
            goto done;
        func_0053A890(timer, &elapsed);
        if (elapsed > 0x17318)
            return 0xC350;
        func_0053A998(2);
        goto again;
    }
    goto out;
done:
    ret = 0;
out:
    return ret;
}
