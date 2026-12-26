
#include "race/geometry_info.h"
extern "C" int func_00459178(CarGeometryInfo *p) {
    switch (p->kind) {
    case 0: return 0;
    case 32: case 33: return 1;
    case 16: case 17: return 2;
    default: return 3;
    }
}
