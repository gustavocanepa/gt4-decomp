/* Expat 1.95.7 XML_SetStartElementHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x3C, expat's m_startElementHandler. */
#include "types.h"
struct network__writeWordAt0x3CLayout {
    char pad0[0x3C];
    s32 startElementHandler;
};

extern "C" void network__writeWordAt0x3C(struct network__writeWordAt0x3CLayout *parser, s32 handler) {
    parser->startElementHandler = handler;
}
