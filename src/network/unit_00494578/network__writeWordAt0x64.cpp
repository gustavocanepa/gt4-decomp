/* Expat 1.95.7 XML_SetUnparsedEntityDeclHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x64, expat's m_unparsedEntityDeclHandler. */
#include "types.h"
struct network__writeWordAt0x64Layout {
    char pad0[0x64];
    s32 unparsedEntityDeclHandler;
};

extern "C" void network__writeWordAt0x64(struct network__writeWordAt0x64Layout *parser, s32 handler) {
    parser->unparsedEntityDeclHandler = handler;
}
