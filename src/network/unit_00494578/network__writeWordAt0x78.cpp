/* Expat 1.95.7 XML_SetExternalEntityRefHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x78, expat's m_externalEntityRefHandler. */
#include "types.h"
struct network__writeWordAt0x78Layout {
    char pad0[0x78];
    s32 externalEntityRefHandler;
};

extern "C" void network__writeWordAt0x78(struct network__writeWordAt0x78Layout *parser, s32 handler) {
    parser->externalEntityRefHandler = handler;
}
