#include "types.h"
#include "adhoc_operator.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 selfish;
};

struct HeapInfo {
    const char *name;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct OperatorInstruction {
    char pad0[8];
    OperatorSymbol symbol;
    OperatorMethod op;
};

struct SymbolTemp {
    OperatorSymbol symbol;
    char pad[0xC];
};

extern Rep D_00659FA8;

extern "C" void func_002FFA40(void *arg0, Str *operatorName);
extern "C" s32 HSymID__GetID(Str *operatorName);
extern "C" char *func_005C2560(Rep *emptyRep);
extern "C" struct HeapInfo *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

extern "C" void mBinaryAssignOperator__read(OperatorInstruction *self, void *reader) {
    Str operatorName;
    SymbolTemp temporary;
    OperatorSymbol *destination = &self->symbol;
    OperatorSymbol *source;
    {
        Rep *emptyRep = &D_00659FA8;
        char *text = (char *)(emptyRep + 1);
        if (emptyRep->selfish != 0) {
            text = func_005C2560(emptyRep);
        } else {
            emptyRep->ref++;
        }
        operatorName.p = text;
    }
    func_002FFA40(reader, &operatorName);
    source = &temporary.symbol;
    source->id = HSymID__GetID(&operatorName);
    if (destination != source) {
        destination->id = source->id;
    }
    {
        OperatorMethod method = lookupOperatorBySymbolId(destination);
        self->op = method;
    }
    {
        Rep *rep = (Rep *)(operatorName.p - 0x10);
        if (--rep->ref == 0) {
            s32 size = rep->cap + 0x10;
            adhoc__deallocateAligned(rep, size, 4, typeInfo__Char()->name);
        }
    }
}
