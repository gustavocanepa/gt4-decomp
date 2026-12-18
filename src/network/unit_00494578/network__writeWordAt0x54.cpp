/* Expat 1.95.7 XML_SetEndCdataSectionHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x54, expat's m_endCdataSectionHandler. */
#include "types.h"
struct network__writeWordAt0x54Layout {
    char pad0[0x54];
    s32 endCdataSectionHandler;
};

extern "C" void network__writeWordAt0x54(struct network__writeWordAt0x54Layout *parser, s32 handler) {
    parser->endCdataSectionHandler = handler;
}
