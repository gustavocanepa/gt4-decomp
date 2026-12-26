#ifndef GT4_LOOKUP_RESULT_H
#define GT4_LOOKUP_RESULT_H

/* Default construction binds the static store, and both the successful and
 * copy constructors match the original with a non-null reference member.
 * These are inferred types; the original class name is not known. */
struct Obj;
struct LookupName { char text[0x41]; };
struct LookupResult {
    Obj &store;
    int pageRef, entryCount, recordId;
    unsigned char isDefault;
    LookupName name;
    LookupResult() throw() __asm__("func_004B2CD0");
    LookupResult(Obj &, int, int, int) throw() __asm__("func_004B2CF8");
    LookupResult(const LookupResult &) throw() __asm__("func_004B2D30");
};

#endif
