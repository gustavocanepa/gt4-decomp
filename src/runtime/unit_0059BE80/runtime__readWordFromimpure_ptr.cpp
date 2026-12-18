extern int _impure_ptr;

int runtime__readWordFromimpure_ptr(void) {
    return _impure_ptr;
}
