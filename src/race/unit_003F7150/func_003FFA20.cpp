#include "camera_spot.h"

extern "C" CameraSpot *func_003FFA20(CameraSpotList *list) {
    return &list->spots[list->selected];
}
