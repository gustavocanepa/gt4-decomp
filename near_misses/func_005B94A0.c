/* compiler: ee-gcc2.9-991111 */
/* NOT MATCHING: 8 of 42 instructions differ, register choices only. Not part of the build.
 * reason and the saved gp swap s2/s3, and the handler reload lands in v1 instead of a2. Saving
 * and switching $gp through the header's separate GetGp()/SetGp() is the likely cause. */
/* Run the registered callbacks of one table: the 32-entry system table when
 * system is nonzero, else the user table installed by func_005B9310. Each
 * set entry is called with reason and its own argument under the gp it was
 * registered with (func_005B9390); the caller's gp is restored at the end.
 * Called with reason 0 before an IOP reboot (func_005B6FC8) and 1 after it
 * (func_005B7148). */
#include "ee_kernel.h"
struct Entry {
    void (*handler)(int, void *);
    void *arg;
    void *gp;
    int pad;
};
extern struct Entry D_0088C348[];
extern struct Entry *D_00659310;
extern int D_00659314;
void func_005B94A0(int system, int reason) {
    struct Entry *table;
    int count, i;
    void *gp;
    if (system) {
        table = D_0088C348;
        count = 32;
    } else {
        table = D_00659310;
        count = D_00659314;
    }
    gp = GetGp();
    for (i = 0; i < count; i++) {
        if (table[i].handler) {
            SetGp(table[i].gp);
            table[i].handler(reason, table[i].arg);
        }
    }
    SetGp(gp);
}
