/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "adhoc_operator.h"

struct OperatorEntry {
    const struct OperatorSymbol *symbol;
    struct OperatorMethod method;
};

extern struct OperatorEntry adhoc__operatorTable[28];
extern struct OperatorMethod adhoc__defaultOperator;

struct OperatorMethod lookupOperatorBySymbolId(const struct OperatorSymbol *symbol)
{
    int i;
    /* Each translation unit owns separate symbol objects with the same IDs. */
    for (i = 0; i < 28; i++) {
        if (symbol->id == adhoc__operatorTable[i].symbol->id)
            return adhoc__operatorTable[i].method;
    }
    return adhoc__defaultOperator;
}
