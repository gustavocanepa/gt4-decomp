extern int object_mutex;

int runtime__readWordFromobject_mutex(void) {
    return object_mutex;
}
