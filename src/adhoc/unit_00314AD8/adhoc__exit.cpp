/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" void newlib__exit(int) throw() __attribute__((noreturn));
extern "C" void adhoc__exit(void) {
    newlib__exit(0);
}
extern "C" void empty_return_stub(void) {}
