/* Expat 1.95.7 XML_SetStartCdataSectionHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x50, expat's m_startCdataSectionHandler. */
#include "types.h"
struct network__writeWordAt0x50Layout {
    char pad0[0x50];
    s32 startCdataSectionHandler;
};

extern "C" void network__writeWordAt0x50(struct network__writeWordAt0x50Layout *parser, s32 handler) {
    parser->startCdataSectionHandler = handler;
}
