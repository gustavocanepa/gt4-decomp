/* Expat 1.95.7 XML_SetProcessingInstructionHandler (identified by address with tools/libmatch.py scan expat): stores the callback in the parser field at +0x48, expat's m_processingInstructionHandler. */
#include "types.h"
struct network__writeWordAt0x48Layout {
    char pad0[0x48];
    s32 processingInstructionHandler;
};

extern "C" void network__writeWordAt0x48(struct network__writeWordAt0x48Layout *parser, s32 handler) {
    parser->processingInstructionHandler = handler;
}
