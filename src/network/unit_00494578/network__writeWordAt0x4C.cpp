/* Expat 1.95.7 XML_SetCommentHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x4C, expat's m_commentHandler. */
#include "types.h"
struct network__writeWordAt0x4CLayout {
    char pad0[0x4C];
    s32 commentHandler;
};

extern "C" void network__writeWordAt0x4C(struct network__writeWordAt0x4CLayout *parser, s32 handler) {
    parser->commentHandler = handler;
}
