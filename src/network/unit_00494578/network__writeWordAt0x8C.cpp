/* Expat 1.95.7 XML_SetAttlistDeclHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x8C, expat's m_attlistDeclHandler. */
#include "types.h"
struct network__writeWordAt0x8CLayout {
    char pad0[0x8C];
    s32 attlistDeclHandler;
};

extern "C" void network__writeWordAt0x8C(struct network__writeWordAt0x8CLayout *parser, s32 handler) {
    parser->attlistDeclHandler = handler;
}
