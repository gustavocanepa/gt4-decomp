#ifndef GT4_MOTION_NAME_QUERY_H
#define GT4_MOTION_NAME_QUERY_H

/* Provisional layout recovered from the motion-query constructor and callbacks. */
struct MotionQueryBase {
    int status;
    void *vptr;
    char pad8[0x4C - 8];
    MotionQueryBase() asm("func_0042C970");
};

struct MotionNameQuery : MotionQueryBase {
    char pad4C[0x40C - 0x4C];
    int cnt;
    void *matrix;
    const char *name;
    char pad418[8];
    MotionNameQuery(const char *, void *) asm("func_0042AA00");
};

#endif
