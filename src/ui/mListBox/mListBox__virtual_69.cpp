/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef short s16;

// Provisional one-word reference-counted handle. Special members use the
// recovered external constructors and destructors to preserve ownership.
struct Ref {
    void *p;
    void *get() const { return p; }
    Ref(const int &) __asm__("func_00309348");
    Ref(const Ref &) __asm__("func_00309360");
    ~Ref() __asm__("func_00309378");
};

struct IntRef : Ref {
    IntRef(int) __asm__("func_002FE278");
    ~IntRef() __asm__("func_002FC870");
};

struct ArrayObj {
    Ref push(const Ref &) __asm__("func_002EEEB0");
};

struct Array : Ref {
    Array(const Array &) __asm__("func_002ED5A8");
    Array() __asm__("func_002EFBF0");
    ~Array() __asm__("func_002ED5C0");
    ArrayObj *operator->() { return (ArrayObj *)p; }
};

struct Callback {
    void *p;
    void *get() const { return p; }
};

// Provisional partial mListBox layout, recovered from matched accessors
// and the list-box reset/initialization method (virtual slot 68).
struct RangeState {
    char unknown_0[0xc0];
    float defaultWidth;
    float defaultHeight;
    char unknown_c8[0x2c];
    float interpolation;
    float magnification;
    float focusAlignment;
    float contentAlignment;
    float crossAlignment;
    int focusActive;
    char unknown_10c[0x4];
    Callback expiredCallback;
    Callback visibleCallback;
    Callback focusCallback;
    int focusWidget;
    float scrollPosition;
    int focusIndex;
    int previousFocus;
    int dragIndex;
    int pendingFocus;
    char unknown_134[0x8];
    int first, last, otherFirst, otherLast;
    char unknown_14c[4];
    int resetVisibility;
    // Item visibility flag and signed 16-bit expiration counter.
    int marked(int) __asm__("func_002B52F8");
    void mark(int, int) __asm__("func_002B5358");
    s16 counter(int) __asm__("func_002B53D8");
    void setCounter(int, int) __asm__("func_002B5438");
};

// The factory returns a nontrivial handle via the hidden result pointer.
struct EventObject { char unknown[0x14]; int kind; };
struct Event {
    EventObject *p;
    Event(const Event &) __asm__("func_0020D188");
    ~Event() __asm__("func_0020D1B8");
};
struct Context { char unknown[0x10]; void *queue; };
extern "C" int hArray__size(ArrayObj *);
extern "C" Event func_0020D738(const Callback &, int, ...);
extern "C" void func_0028EA70(EventObject *, RangeState *);
extern "C" void func_00250CE0(void *, const Event *);

// Keep the factory result alive for the entire dispatch expression.
// Queue insertion copies the handle; its destructor runs after insertion.
template<int kind>
static inline void sendEvent(const Event &event, RangeState *state, Context *context)
{
    event.p->kind = kind;
    func_0028EA70(event.p, state);
    func_00250CE0(context->queue, &event);
}

// List-box fields recovered from the constructor and matched accessors.
struct Item { char unknown[0x14]; float width, height; };
extern "C" void mColorChipFace__noOp(RangeState *, Context *, int);
extern char D_008381C8[];
extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);
extern "C" void mListBox__setFocusIndex(RangeState *, int);
extern "C" float func_002B2400(RangeState *);
// Matched leaf accessor; it cannot throw.
extern "C" float func_002B1FE0(RangeState *) throw();
extern "C" float ui__readFloatAt0xB8_002D4980(RangeState *);
extern "C" float mListBox__get_width(RangeState *);
extern "C" float mListBox__getTotal(RangeState *);
extern "C" float func_002B2340(RangeState *);
extern "C" int mListBox__getTotalItemCount(RangeState *);
extern "C" int mListBox__get_total_item_count(RangeState *);
extern "C" Item *func_002B49B8(RangeState *, int);
extern "C" float func_002B1FB8(RangeState *);
extern "C" float func_002B2158(RangeState *);
extern "C" void func_002B2188(RangeState *, float, float);
extern "C" float func_002B2128(RangeState *);
extern "C" float func_002B2060(RangeState *, int);
extern "C" void func_002B20A0(RangeState *, int, float, float);
extern "C" float func_002B2020(RangeState *, int);
extern "C" void mListBox__setItemActive(RangeState *, int, int);
static inline int ceilPositive(float f) {
    int n = (int)f;
    int r = (f - (float)n > 0.0f);
    r += n;
    return r;
}

// Materialize the selected bound as a value from a const reference.
// This preserves the independent saved bound and shared traversal cursor
// in the historical compiler. The original helper's name is unknown.
static inline int copyBound(const int &value) { return value; }

extern "C" void mListBox__virtual_69(RangeState *state, Context *context) {
    mColorChipFace__noOp(state, context, 0);
    acquireLock(D_008381C8);
    if (state->resetVisibility) {
        state->resetVisibility = 0;
        for (int i = state->first; i <= state->last; ++i)
            state->mark(i, 0);
        state->first = 0;
        state->last = -1;
    }
    if (state->pendingFocus >= 0) {
        mListBox__setFocusIndex(state, state->pendingFocus);
        state->scrollPosition = func_002B2400(state);
        state->pendingFocus = -1;
    }
    if (state->focusIndex >= 0) {
        // Smoothly scroll toward the focused item, then clamp the visible range.
        float stride = func_002B1FE0(state) + ui__readFloatAt0xB8_002D4980(state);
        float width = mListBox__get_width(state);
        float total = mListBox__getTotal(state);
        float target = func_002B2400(state);
        const float threshold = 0x1.999998p-4f;
        float pos = state->scrollPosition;
        if (target != pos) {
            float delta = pos - target;
            if (width < delta) state->scrollPosition = target + width;
            else if (delta < -width) state->scrollPosition = target - width;
            else {
                float step = target - pos;
                step *= state->interpolation;
                float next = (-threshold <= step && step <= threshold) ? target : pos + step;
                pos = next;
                state->scrollPosition = pos;
            }
        }
        state->otherFirst = state->first;
        state->otherLast = state->last;
        if (total < width) {
            state->first = 0;
            state->last = mListBox__getTotalItemCount(state) - 1;
        } else {
            float before = (width - func_002B2340(state)) * state->focusAlignment;
            float after = (width - func_002B2340(state)) * (1.0f - state->focusAlignment);
            if (target < state->scrollPosition) before += state->scrollPosition - target;
            if (state->scrollPosition < target) after += target - state->scrollPosition;
            int leftCount = ceilPositive(before / stride);
            int rightCount = ceilPositive(after / stride);
            state->first = state->focusIndex - leftCount;
            state->last = state->focusIndex + rightCount;
            int shift = state->first < 0 ? -state->first : 0;
            if (state->last >= mListBox__getTotalItemCount(state))
                shift = mListBox__getTotalItemCount(state) - state->last - 1;
            state->first += shift;
            state->last += shift;
            if (state->first < 0) state->first = 0;
            if (state->last >= mListBox__getTotalItemCount(state))
                state->last = mListBox__getTotalItemCount(state) - 1;
        }
        // Update dimensions and positions of visible items and the focus widget.
        float position = state->scrollPosition + state->first * stride;
        if (total < width) position += (width - total) * state->contentAlignment;
        for (int i = state->first; i <= state->last; ++i) {
            if (i < mListBox__get_total_item_count(state)) {
                float desiredW = state->defaultWidth, desiredH = state->defaultHeight;
                if (i == state->focusIndex) {
                    desiredW *= state->magnification;
                    desiredH *= state->magnification;
                }
                float w = func_002B49B8(state, i)->width;
                float h = func_002B49B8(state, i)->height;
                if (w <= 0.0f) w = state->defaultWidth;
                if (h <= 0.0f) h = state->defaultHeight;
                if (desiredW != w) {
                    float d = (desiredW - w) * state->interpolation;
                    float next = (-threshold <= d && d <= threshold) ? desiredW : w + d;
                    w = next;
                }
                if (desiredH != h) {
                    float d = (desiredH - h) * state->interpolation;
                    float next = (-threshold <= d && d <= threshold) ? desiredH : h + d;
                    h = next;
                }
                func_002B49B8(state, i)->width = w;
                func_002B49B8(state, i)->height = h;
                if (state->focusWidget && i == state->focusIndex) {
                    float cross = func_002B1FB8(state) - func_002B2158(state);
                    func_002B2188(state, position, cross * state->crossAlignment);
                    position += func_002B2128(state);
                }
                float cross = func_002B1FB8(state) - func_002B2060(state, i);
                func_002B20A0(state, i, position, cross * state->crossAlignment);
                position += func_002B2020(state, i) + ui__readFloatAt0xB8_002D4980(state);
                if (state->dragIndex < 0) mListBox__setItemActive(state, i, 0);
            } else if (state->focusWidget && i == state->focusIndex) {
                float cross = func_002B1FB8(state) - func_002B2158(state);
                func_002B2188(state, position, cross * state->crossAlignment);
            }
        }
        if (state->dragIndex < 0) mListBox__setItemActive(state, state->focusIndex, state->focusActive);

        // Diff the current and previous visible intervals. Keep the overlap
        // for expiration-counter updates, collecting event arguments by value.
        Array changed, expired;
        int i;
        int first = state->first, other = state->otherFirst, left;
        if (first < other) {
            int end = state->last < other ? state->last : other - 1;
            for (i = first; i <= end; ++i)
                if (!state->marked(i)) {
                    state->mark(i, 1);
                    state->setCounter(i, 0);
                    changed->push(IntRef(i));
                }
            left = end + 1;
        } else if (other < first) {
            int end = state->otherLast < first ? state->otherLast : first - 1;
            for (i = other; i <= end; ++i)
                if (state->marked(i)) {
                    state->mark(i, 0);
                    state->setCounter(i, 0);
                    changed->push(IntRef(i));
                }
            left = end + 1;
        } else left = first;

        int last = state->last, otherLast = state->otherLast, right;
        if (last > otherLast) {
            int start = copyBound(otherLast < state->first ? state->first : otherLast + 1);
            for (i = start; i <= last; ++i)
                if (!state->marked(i)) {
                    state->mark(i, 1);
                    state->setCounter(i, 0);
                    changed->push(IntRef(i));
                }
            right = start - 1;
        } else if (last < otherLast) {
            int start = copyBound(last < state->otherFirst ? state->otherFirst : last + 1);
            for (i = start; i <= otherLast; ++i)
                if (state->marked(i)) {
                    state->mark(i, 0);
                    state->setCounter(i, 0);
                    changed->push(IntRef(i));
                }
            right = start - 1;
        } else right = last;

        for (i = left; i <= right; ++i) {
            int count = state->counter(i);
            if (count > 0) {
                if (--count == 0)
                    expired->push(IntRef(i));
                state->setCounter(i, count);
            }
        }

        // Emit visibility, focus-change and expiration events in retail order.
        if (state->visibleCallback.get() && hArray__size(changed.operator->())) {
            sendEvent<10>(func_0020D738(state->visibleCallback, 2, context, changed.p), state, context);
        }
        if (state->focusCallback.get() && state->focusIndex >= 0 && state->focusIndex != state->previousFocus) {
            IntRef now(state->focusIndex);
            IntRef previous(state->previousFocus);
            state->previousFocus = state->focusIndex;
            sendEvent<10>(func_0020D738(state->focusCallback, 3, context, now.get(), previous.get()), state, context);
        }
        if (state->expiredCallback.get() && hArray__size(expired.operator->())) {
            sendEvent<20>(func_0020D738(state->expiredCallback, 2, context, expired.p), state, context);
        }
    }
    releaseLock(D_008381C8);
}
