#include "lookup_result.h"
extern char D_00851180[];
LookupResult::LookupResult() throw()
    : store(*(Obj *)D_00851180), pageRef(-1), entryCount(-1), recordId(-1), isDefault(1) {}
