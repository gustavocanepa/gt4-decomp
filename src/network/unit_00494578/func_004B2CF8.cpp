/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Constructs a lookup result from the paged store, the page reference, the entry count and the record id
 * (func_004B33D8 builds it after a successful search; func_004B2CD0 fills the default result instead and
 * func_004B2D30 copies one). The default flag is cleared and the 0x41-byte name buffer is zeroed with memset. */
extern "C" void *memset(void *, int, unsigned int) __asm__("func_005A48D8");
struct Obj;
struct Result {
    Obj *const store;
    int pageRef;
    int entryCount;
    int recordId;
    unsigned char isDefault;
    char name[0x41];
    Result(Obj *store, int pageRef, int entryCount, int recordId) __asm__("func_004B2CF8");
};
Result::Result(Obj *s, int page, int count, int id)
    : store(s), pageRef(page), entryCount(count), recordId(id), isDefault(0) {
    memset(name, 0, sizeof name);
}
