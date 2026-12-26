#ifndef GT4_SELECTION_RANGE_H
#define GT4_SELECTION_RANGE_H
/* Widget constructors and accessors establish five 32-bit EE slots.
 * repeat is the script property's real role. outside is written when the
 * index wraps; no reader has been established. The class and field names
 * are inferred. The return type bool is supported by sibling predicates
 * and script bindings but cannot be distinguished from int by these bytes. */
struct SelectionRange {
    int cur, min, max;
    bool repeat, outside;
};
#endif
