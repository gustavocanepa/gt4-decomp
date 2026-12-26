/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "lookup_result.h"
LookupResult::LookupResult(const LookupResult &b) throw()
    : store(b.store), pageRef(b.pageRef), entryCount(b.entryCount),
      recordId(b.recordId), isDefault(b.isDefault), name(b.name) {}
