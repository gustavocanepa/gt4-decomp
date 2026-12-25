/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Constructs the result of a successful record lookup (func_004B33D8) from the paged store that was searched, the
 * page reference, the entry count and the record id. The default flag is cleared and the name buffer is zeroed.
 * func_004B2CD0 constructs the default result, which refers to the static store D_00851180, and func_004B2D30
 * copies a result. */
extern "C" void *memset(void *, int, unsigned int);
struct Obj;
struct Result {
    Obj &store;
    int pageRef;
    int entryCount;
    int recordId;
    unsigned char isDefault;
    char name[0x41];
    Result(Obj &store, int pageRef, int entryCount, int recordId) __asm__("func_004B2CF8");
};
Result::Result(Obj &s, int page, int count, int id)
    : store(s), pageRef(page), entryCount(count), recordId(id), isDefault(0) {
    memset(name, 0, sizeof name);
}
