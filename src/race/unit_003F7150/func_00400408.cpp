#include "camera_spot.h"

static inline void select(CameraSpotList *list, int index) {
    if (index >= 0 && index < list->count) {
        list->selected = index;
    }
}

/* Moves the selection by `step`, wrapping at both ends; returns whether it changed. */
extern "C" bool func_00400408(CameraSpotList *list, int step) {
    int old = list->selected;
    int index = old + step;
    if (index < 0) {
        index = list->count - 1;
    }
    if (index >= list->count) {
        index = 0;
    }
    select(list, index);
    return old != list->selected;
}
