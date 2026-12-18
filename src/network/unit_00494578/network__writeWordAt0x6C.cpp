/* Expat 1.95.7 XML_SetStartNamespaceDeclHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x6C, expat's m_startNamespaceDeclHandler. */
#include "types.h"
struct network__writeWordAt0x6CLayout {
    char pad0[0x6C];
    s32 startNamespaceDeclHandler;
};

extern "C" void network__writeWordAt0x6C(struct network__writeWordAt0x6CLayout *parser, s32 handler) {
    parser->startNamespaceDeclHandler = handler;
}
