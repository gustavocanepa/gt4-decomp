#include "race/geometry_info.h"
struct NormalGeometry {
    char pad[8];
    CarGeometryInfo *info;
};
extern "C" CarGeometryInfo *func_0038D0B8(void *geometry) {
    return ((NormalGeometry *)geometry)->info;
}
