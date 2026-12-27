#ifndef GT4_CAMERA_SPOT_H
#define GT4_CAMERA_SPOT_H

/* The list of spots func_003FFD10 collects around a car for the camera at +0xC04 of the camera
 * manager (func_00375C08). The layouts are the ones the functions read and write; all names are
 * inferred. */
struct SpotVec {
    float v[3];
#ifdef __cplusplus
    float &operator[](int i) { return v[i]; }
    const float &operator[](int i) const { return v[i]; }
#endif
};

struct CourseNode;
struct CourseScene;

struct CameraSpot {
    struct CourseNode *node;    /* 0x00: the course node it was made from, or 0 */
    struct SpotVec pos;         /* 0x04 */
    struct SpotVec dir;         /* 0x10: angles in degrees */
    float maxFov;               /* 0x1C */
    float dist;                 /* 0x20: distance to the car */
    float angle;                /* 0x24 */
    float halfFov;              /* 0x28 */
    float bottom;               /* 0x2C: height range */
    float top;                  /* 0x30 */
    struct SpotVec offset;      /* 0x34 */
    float fov;                  /* 0x40 */
    float dist2;                /* 0x44 */
    int unk48, unk4C, unk50, unk54;
    float unk58;
    char pad5C[0x10];
    unsigned flags;             /* 0x6C: low half never set, see func_003FFD10 */
    char pad70[4];
};

struct CameraSpotList {
    struct CourseScene *course; /* 0x00 */
    int count;                  /* 0x04 */
    struct CameraSpot *spots;   /* 0x08: room for 64 */
    int selected;               /* 0x0C */
    void *buffer;               /* 0x10 */
    void *vtable;               /* 0x14 */
};

/* Where a camera is and how it looks; func_00375C08 passes the current one. */
struct CameraPlacement {
    struct SpotVec pos;
    struct SpotVec dir;
    float fov;
};

typedef char CameraSpot_size_check[sizeof(struct CameraSpot) == 0x74 ? 1 : -1];
typedef char CameraSpotList_size_check[sizeof(struct CameraSpotList) == 0x18 ? 1 : -1];
typedef char CameraPlacement_size_check[sizeof(struct CameraPlacement) == 0x1C ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif
void func_003FF9A0(struct CameraSpotList *list);                                /* frees and clears it */
struct CameraSpot *func_003FFA00(struct CameraSpotList *list, int index);
struct CameraSpot *func_003FFA20(struct CameraSpotList *list);                  /* the selected spot */
#ifdef __cplusplus
}
#endif

#endif
