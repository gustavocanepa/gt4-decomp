/* Expat 1.95.7 XML_SetXmlDeclHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x94, expat's m_xmlDeclHandler. */
#include "types.h"
struct network__writeWordAt0x94Layout {
    char pad0[0x94];
    s32 xmlDeclHandler;
};

extern "C" void network__writeWordAt0x94(struct network__writeWordAt0x94Layout *parser, s32 handler) {
    parser->xmlDeclHandler = handler;
}
