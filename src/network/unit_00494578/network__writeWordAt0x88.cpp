/* Expat 1.95.7 XML_SetElementDeclHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x88, expat's m_elementDeclHandler. */
#include "types.h"
struct network__writeWordAt0x88Layout {
    char pad0[0x88];
    s32 elementDeclHandler;
};

extern "C" void network__writeWordAt0x88(struct network__writeWordAt0x88Layout *parser, s32 handler) {
    parser->elementDeclHandler = handler;
}
