#ifndef GT4_COURSE_SCENE_H
#define GT4_COURSE_SCENE_H

/* What the ground and wall tests take: func_003FE358 (height of the ground under a point) and
 * func_003FE7B0 (nearest wall between two points). Only the two words read so far are known, and the
 * names are inferred. */
struct CourseScene {
    int unk0;
    void *data;     /* 0x04: holds the runway (CourseData__getRunway) */
};

#endif
