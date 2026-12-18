/* Expat 1.95.7 XML_SetSkippedEntityHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x80, expat's m_skippedEntityHandler. */
#include "types.h"
struct network__writeWordAt0x80Layout {
    char pad0[0x80];
    s32 skippedEntityHandler;
};

extern "C" void network__writeWordAt0x80(struct network__writeWordAt0x80Layout *parser, s32 handler) {
    parser->skippedEntityHandler = handler;
}
