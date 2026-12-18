/* Expat 1.95.7 XML_SetEndDoctypeDeclHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x60, expat's m_endDoctypeDeclHandler. */
#include "types.h"
struct network__writeWordAt0x60Layout {
    char pad0[0x60];
    s32 endDoctypeDeclHandler;
};

extern "C" void network__writeWordAt0x60(struct network__writeWordAt0x60Layout *parser, s32 handler) {
    parser->endDoctypeDeclHandler = handler;
}
