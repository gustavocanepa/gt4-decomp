#ifndef GT4_VIEW_ACCESS_H
#define GT4_VIEW_ACCESS_H

/* The first accessor returns the view's address (its leading rectangle).
 * The other two load pointers at +0x10 and +0x1C. Both the render-context
 * callers and MModel virtual 02 dereference these results as objects.
 * The pointee types are use-specific; no class identity is asserted. */
extern "C" void *func_0021A760(void *);
extern "C" void *func_0021A798(void *) throw();
extern "C" void *func_0021A7C8(void *);

#endif
