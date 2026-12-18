/* Expat 1.95.7 XML_SetEntityDeclHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x90, expat's m_entityDeclHandler. */
#include "types.h"
struct network__writeWordAt0x90Layout {
    char pad0[0x90];
    s32 entityDeclHandler;
};

extern "C" void network__writeWordAt0x90(struct network__writeWordAt0x90Layout *parser, s32 handler) {
    parser->entityDeclHandler = handler;
}
