/* Expat 1.95.7 XML_SetEndNamespaceDeclHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x70, expat's m_endNamespaceDeclHandler. */
#include "types.h"
struct network__writeWordAt0x70Layout {
    char pad0[0x70];
    s32 endNamespaceDeclHandler;
};

extern "C" void network__writeWordAt0x70(struct network__writeWordAt0x70Layout *parser, s32 handler) {
    parser->endNamespaceDeclHandler = handler;
}
