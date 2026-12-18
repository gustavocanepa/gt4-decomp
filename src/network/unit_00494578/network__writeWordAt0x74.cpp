/* Expat 1.95.7 XML_SetNotStandaloneHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x74, expat's m_notStandaloneHandler. */
#include "types.h"
struct network__writeWordAt0x74Layout {
    char pad0[0x74];
    s32 notStandaloneHandler;
};

extern "C" void network__writeWordAt0x74(struct network__writeWordAt0x74Layout *parser, s32 handler) {
    parser->notStandaloneHandler = handler;
}
