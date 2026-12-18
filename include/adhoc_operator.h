#ifndef ADHOC_OPERATOR_H
#define ADHOC_OPERATOR_H

/* EE GCC 2.96 member pointer, as returned by the operator lookup. The
 * interpreter copies both words and invokes the method on the left operand.
 * Keep the packed first word intact (this adjustment and vtable index). */
struct OperatorMethod {
    unsigned int adjustmentAndIndex;
    unsigned int vptrOffset;
};

struct OperatorSymbol {
    int id;
};

#ifdef __cplusplus
extern "C"
#endif
struct OperatorMethod lookupOperatorBySymbolId(const struct OperatorSymbol *symbol);

#endif
