/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Initializes a successful paged-store lookup result and clears its name. */
#include "lookup_result.h"
extern "C" void *memset(void *, int, unsigned int);
LookupResult::LookupResult(Obj &s, int page, int count, int id) throw()
    : store(s), pageRef(page), entryCount(count), recordId(id), isDefault(0) {
    memset(name.text, 0, sizeof name.text);
}
