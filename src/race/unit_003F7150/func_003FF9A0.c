#include "camera_spot.h"

void free(void *);

/* Releases both blocks and empties the list. */
void func_003FF9A0(struct CameraSpotList *list) {
    if (list->spots != 0) {
        free(list->spots);
        list->spots = 0;
    }
    if (list->buffer != 0) {
        free(list->buffer);
        list->buffer = 0;
    }
    list->count = 0;
    list->selected = 0;
    list->course = 0;
}
