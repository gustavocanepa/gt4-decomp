/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"

struct NetworkScript {
    char unknown[0x1BC];
    void *receiver;
};

struct NetworkState {
    char unknown[0x190];
    int pendingMessages;
};

// The string representation header immediately precedes the character data.
struct StringRep {
    u32 length, capacity, references, selfish;
};

struct String {
    char *data;
    char reserved[12];
};

struct AllocatorInfo {
    const char *name;
};

extern StringRep D_00659FA8;
extern NetworkState D_00645570;
extern int D_00618E14;                 // Set while a script callback is running.
extern const char *D_00618E18[];       // Scalar event code to callback name.
extern char D_00696E40[], D_00696E50[]; // onSystemMessage, onBuddyAddRequest.
extern char D_00696E68[], D_00696E88[], D_00696EA8[]; // Denied, accepted, failed.

extern "C" char *func_005C2560(StringRep *);
extern "C" String *func_005C2630(String *, u32, u32, const char *, u32);
extern "C" u32 strlen(const char *);
extern "C" AllocatorInfo *typeInfo__Char();
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void *RefHandle__initEmpty_002FA120(void *);
extern "C" void hFunctionObjectHandle__destroy(void *, int);
extern "C" s32 HSymID__GetID(String *);
extern "C" void func_003069F8(void *, void *, s32 *);
extern "C" void RefHandle__initEmpty_0030BB18(void *);
extern "C" void RefHandle__destroy_00309378(void *, int);
extern "C" void func_002117A0(void *);
extern "C" s32 ui__readWordAt0x20_00213158(s32);
extern "C" s32 ui__readWordIndexedAt0xBCStride4(s32, s32);
extern "C" void mManagerHandle__destroy(void *, int);
extern "C" void mRenderContextHandle__initRetained(void *, const s32 *);
extern "C" void mRenderContextHandle__destroy(void *, int);
extern "C" void adhoc__boxInt(s32 *, s32);
extern "C" void HInt__dtor(s32 *, int);
extern "C" void hString__allocateHandle(s32 *, String *);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" int func_004F23D8(NetworkState *);
extern "C" int func_004F2308(NetworkState *, char *, int);
extern "C" int network__isNonzeroAt0x39AC(NetworkState *);
extern "C" int network__isNonzeroAt0x3BFC(NetworkState *);
extern "C" void func_004F4A40(NetworkState *, int, int);
extern "C" int func_004F45F8(NetworkState *, int);
extern "C" void mUpdateContext__Sync(int);
extern "C" int func_001F1368(NetworkScript *);

// Internal queue records. Each pop copies the decoded record into caller storage.
struct BuddyRequest {
    int account;
    char name[32];
};

struct BuddyResponse {
    int status, account;
    char name[32];
};

extern "C" void *func_004F48E8(BuddyRequest *, NetworkState *);
extern "C" void *func_004F4B00(BuddyResponse *, NetworkState *);

inline void *operator new[](unsigned int, void *storage) { return storage; }

struct Value {
    int object;
    Value() { RefHandle__initEmpty_0030BB18(this); }
};

// The event handlers run in sequence and reuse stack storage. For buddy
// notifications the callback name is released before the argument array is built.
struct EventFrame {
    int callback[4], result[4];
    String name;
    int args[4], temporary[4];
};

struct MessageFrame {
    String message;
    char unused[0x40];
    char chunk[0x101];
    char align[15];
    int callback[4], result[4];
    String name;
    int args[4], temporary[4];
};

union NameOrArgs {
    String name;
    int args[4];
};

template<class Record, int Padding> struct BuddyFrame {
    Record info;
    char align[Padding];
    int callback[4], result[4];
    NameOrArgs workspace;
    int temporary[4];
    String accountName;
};

union DispatchFrame {
    EventFrame event;
    MessageFrame message;
    BuddyFrame<BuddyRequest, 12> request;
    BuddyFrame<BuddyResponse, 8> response;
};
typedef char CheckDispatchFrame[sizeof(DispatchFrame) == 0x1B0 ? 1 : -1];

static inline char *share_string(StringRep *rep) {
    if (rep->selfish)
        return func_005C2560(rep);
    ++rep->references;
    return (char *)(rep + 1);
}

static inline void construct_string(String *out, const char *text) {
    out->data = share_string(&D_00659FA8);
    func_005C2630(out, 0, (u32)-1, text, strlen(text));
}

static inline void release_string(String *string) {
    StringRep *rep = (StringRep *)(string->data - 0x10);
    if (--rep->references == 0) {
        int size = rep->capacity + 0x10;
        adhoc__deallocateAligned(rep, size, 4, typeInfo__Char()->name);
    }
}

// Retain the replacement before releasing the object previously held by dst.
static inline void assign_value(int *dst, int *src) {
    if (dst != src) {
        int replacement = *src;
        if (replacement)
            RefCounter__retain(replacement);
        int previous = *dst;
        if (previous)
            RefCounter__release(previous);
        *dst = replacement;
    }
}

static inline int current_manager(int *scratch) {
    func_002117A0(scratch);
    int manager = ui__readWordIndexedAt0xBCStride4(ui__readWordAt0x20_00213158(*scratch), 0);
    mManagerHandle__destroy(scratch, 2);
    return manager;
}

// Old G++ virtual entries carry a 'this' adjustment beside the function pointer.
struct ScriptObject {
    char unknown[4];
    char *vtable;
};

struct CallEntry {
    short delta, index;
    void (*call)(void *, int *, int, int *);
};

static inline void invoke(int *handle, int *result, int count, int *args) {
    ScriptObject *object = (ScriptObject *)*handle;
    CallEntry *entry = (CallEntry *)(object->vtable + 0xA8);
    entry->call((char *)object + entry->delta, result, count, args);
}

static inline int result_as_int(int *result) {
    ScriptObject *object = (ScriptObject *)*result;
    struct Entry { short delta, index; int (*call)(void *); };
    Entry *entry = (Entry *)(object->vtable + 0x58);
    return entry->call((char *)object + entry->delta);
}

extern "C" void func_001FADB0(NetworkScript *self) {
    DispatchFrame frame;
    int eventManager, messageManager, requestManager, responseManager;
    int *dispatching;

    if (!self->receiver || D_00618E14)
        return;

    {
        int event = func_004F23D8(&D_00645570);
        const char *name = D_00618E18[event];
        if (name) {
            RefHandle__initEmpty_002FA120(frame.event.callback);
            int *result = frame.event.result;
            construct_string(&frame.event.name, name);
            *result = HSymID__GetID(&frame.event.name);
            func_003069F8(self->receiver, frame.event.callback, result);
            release_string(&frame.event.name);

            if (__builtin_expect(*frame.event.callback, 0)) {
                RefHandle__initEmpty_0030BB18(result);
                int *value = frame.event.args;
                RefHandle__initEmpty_0030BB18(value);
                {
                    int *temporary = frame.event.temporary;
                    eventManager = current_manager(temporary);
                    mRenderContextHandle__initRetained(temporary, &eventManager);
                    assign_value(value, temporary);
                    mRenderContextHandle__destroy(temporary, 2);
                }
                value = result;
                int *guard = &D_00618E14;
                *guard = 1;
                invoke(frame.event.callback, value, 1, frame.event.args);
                *guard = 0;
                int *end = &frame.event.args[1];
                while (frame.event.args != end)
                    RefHandle__destroy_00309378(--end, 2);
                RefHandle__destroy_00309378(value, 2);
            }
            hFunctionObjectHandle__destroy(frame.event.callback, 2);
        }
    }

    {
        int pending = D_00645570.pendingMessages;
        if (__builtin_expect(pending, 1) > 0) {
            frame.message.message.data = share_string(&D_00659FA8);
            int done;
            do {
                done = func_004F2308(&D_00645570, frame.message.chunk, 0x100);
                frame.message.chunk[0x100] = 0;
                func_005C2630(&frame.message.message, ((int *)frame.message.message.data)[-4],
                              0, frame.message.chunk, strlen(frame.message.chunk));
            } while (!done);

            int *callback = frame.message.callback;
            RefHandle__initEmpty_002FA120(callback);
            int *result = frame.message.result;
            construct_string(&frame.message.name, D_00696E40);
            *result = HSymID__GetID(&frame.message.name);
            func_003069F8(self->receiver, callback, result);
            release_string(&frame.message.name);

            if (__builtin_expect(*callback, 0)) {
                RefHandle__initEmpty_0030BB18(result);
                Value *values = new (frame.message.args) Value[2];
                int *args = &values[0].object;
                int *temporary = frame.message.temporary;
                {
                    int *scratch = temporary;
                    messageManager = current_manager(scratch);
                    mRenderContextHandle__initRetained(scratch, &messageManager);
                    assign_value(args, scratch);
                    mRenderContextHandle__destroy(scratch, 2);
                }
                {
                    int *message = &((Value *)frame.message.args)[1].object;
                    hString__allocateHandle(temporary, &frame.message.message);
                    assign_value(message, temporary);
                }
                hStringHandle__destroy(temporary, 2);
                int *guard = &D_00618E14;
                *guard = 1;
                invoke(callback, result, 2, args);
                *guard = 0;
                Value *end = (Value *)frame.message.args + 2;
                while (values != end)
                    RefHandle__destroy_00309378(--end, 2);
                RefHandle__destroy_00309378(result, 2);
            }
            hFunctionObjectHandle__destroy(callback, 2);
            release_string(&frame.message.message);
        }
    }

    if (network__isNonzeroAt0x39AC(&D_00645570)) {
        func_004F48E8(&frame.request.info, &D_00645570);
        int *callback = frame.request.callback;
        RefHandle__initEmpty_002FA120(callback);
        int *result = frame.request.result;
        construct_string(&frame.request.workspace.name, D_00696E50);
        *result = HSymID__GetID(&frame.request.workspace.name);
        func_003069F8(self->receiver, callback, result);
        release_string(&frame.request.workspace.name);

        if (__builtin_expect(*callback, 0)) {
            RefHandle__initEmpty_0030BB18(result);
            Value *values = new (frame.request.workspace.args) Value[3];
            int *args = &values[0].object;
            int *temporary = frame.request.temporary;
            {
                int *scratch = temporary;
                requestManager = current_manager(scratch);
                mRenderContextHandle__initRetained(scratch, &requestManager);
                assign_value(args, scratch);
                mRenderContextHandle__destroy(scratch, 2);
            }
            {
                int *account = &((Value *)frame.request.workspace.args)[1].object;
                adhoc__boxInt(temporary, frame.request.info.account);
                assign_value(account, temporary);
            }
            HInt__dtor(temporary, 2);
            {
                int *nameArg = &((Value *)frame.request.workspace.args)[2].object;
                construct_string(&frame.request.accountName, frame.request.info.name);
                hString__allocateHandle(temporary, &frame.request.accountName);
                assign_value(nameArg, temporary);
                hStringHandle__destroy(temporary, 2);
                release_string(&frame.request.accountName);
            }
            dispatching = &D_00618E14;
            *dispatching = 1;
            invoke(callback, result, 3, args);
            *dispatching = 0;
            func_004F4A40(&D_00645570, result_as_int(result) == 1, frame.request.info.account);
            Value *end = (Value *)frame.request.workspace.args + 3;
            while (values != end)
                RefHandle__destroy_00309378(--end, 2);
            RefHandle__destroy_00309378(result, 2);
        }
        hFunctionObjectHandle__destroy(frame.request.callback, 2);
    }

    if (__builtin_expect(network__isNonzeroAt0x3BFC(&D_00645570), 0)) {
        func_004F4B00(&frame.response.info, &D_00645570);
        int *callback = frame.response.callback;
        RefHandle__initEmpty_002FA120(callback);
        const char *name;
        if (frame.response.info.status == -985) {
            name = D_00696E68;
        } else if (frame.response.info.status == 2) {
            while (!func_004F45F8(&D_00645570, frame.response.info.account))
                mUpdateContext__Sync(1);
            name = func_001F1368(self) ? D_00696E88 : D_00696EA8;
        } else {
            name = D_00696EA8;
        }
        int *result = frame.response.result;
        construct_string(&frame.response.workspace.name, name);
        *result = HSymID__GetID(&frame.response.workspace.name);
        func_003069F8(self->receiver, callback, result);
        release_string(&frame.response.workspace.name);

        if (__builtin_expect(*callback, 0)) {
            RefHandle__initEmpty_0030BB18(result);
            Value *values = new (frame.response.workspace.args) Value[3];
            int *args = &values[0].object;
            int *temporary = frame.response.temporary;
            {
                int *scratch = temporary;
                responseManager = current_manager(scratch);
                mRenderContextHandle__initRetained(scratch, &responseManager);
                assign_value(args, scratch);
                mRenderContextHandle__destroy(scratch, 2);
            }
            {
                int *account = &((Value *)frame.response.workspace.args)[1].object;
                adhoc__boxInt(temporary, frame.response.info.account);
                assign_value(account, temporary);
            }
            HInt__dtor(temporary, 2);
            {
                int *nameArg = &((Value *)frame.response.workspace.args)[2].object;
                construct_string(&frame.response.accountName, frame.response.info.name);
                hString__allocateHandle(temporary, &frame.response.accountName);
                assign_value(nameArg, temporary);
                hStringHandle__destroy(temporary, 2);
                release_string(&frame.response.accountName);
            }
            dispatching = &D_00618E14;
            *dispatching = 1;
            invoke(callback, result, 3, args);
            *dispatching = 0;
            Value *end = (Value *)frame.response.workspace.args + 3;
            while (values != end)
                RefHandle__destroy_00309378(--end, 2);
            RefHandle__destroy_00309378(result, 2);
        }
        hFunctionObjectHandle__destroy(frame.response.callback, 2);
    }
}
