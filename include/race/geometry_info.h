#ifndef RACE_GEOMETRY_INFO_H
#define RACE_GEOMETRY_INFO_H
/* Common leading fields returned by the normal geometry and its wrapper.
 * Payload layout depends on the geometry kind. */
struct CarGeometryInfo {
    unsigned short flags;
    unsigned char kind, variant;
    char pad4[0x4C];
    void *payload;
};
#ifdef __cplusplus
extern "C" {
#endif
struct CarGeometryInfo *func_0038D0B8(void *geometry);
struct CarGeometryInfo *func_0038DC18(void *geometry);
int func_00459178(struct CarGeometryInfo *info);
#ifdef __cplusplus
}
#endif
#endif
