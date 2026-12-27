#include "camera_spot.h"

extern char D_00686100[];

void func_003FF910(struct CameraSpotList *list) {
    list->vtable = D_00686100;
    list->count = 0;
    list->spots = 0;
    list->buffer = 0;
    func_003FF9A0(list);
}
