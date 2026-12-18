/* Expat 1.95.7 XML_SetStartDoctypeDeclHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x5C, expat's m_startDoctypeDeclHandler. */
#include "types.h"
struct network__writeWordAt0x5CLayout {
    char pad0[0x5C];
    s32 startDoctypeDeclHandler;
};

extern "C" void network__writeWordAt0x5C(struct network__writeWordAt0x5CLayout *parser, s32 handler) {
    parser->startDoctypeDeclHandler = handler;
}
