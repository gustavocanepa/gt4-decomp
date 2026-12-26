#ifndef RACE_DRIVER_ANIMATION_H
#define RACE_DRIVER_ANIMATION_H

struct Car;
union DriverShiftPhases {
    unsigned int word;
    struct { unsigned char current[2], previous[2]; } bytes;
};
struct Driver {
    char pad0[0x24];
    unsigned int randomSeed;     /* +0x24 */
    int firstUpdate;             /* +0x28 */
    char pad2C[4];
    DriverShiftPhases phases;    /* +0x30 ... +0x33 */
    char pad34[0xC];
    char frame[0x120];
    char params[0x100];
    char prev[0x100];
    int index;
    int seat;
    int ready;
} __attribute__((aligned(16)));
typedef char DriverSizeCheck[sizeof(Driver) == 0x370 ? 1 : -1];
/* Shifter handles point to the four descriptor words; the second pointer is
 * const because the code retains the initial storage address. */
struct ShifterBase {
    int *a;
    ShifterBase(int *v) throw() __asm__("func_00386608");
};
struct Shifter : ShifterBase {
    int *const b;
    Shifter(int *v) __asm__("func_00386660");
    int *get() const { return a; }
};
typedef char ShifterSizeCheck[sizeof(Shifter) == 8 ? 1 : -1];
#endif
