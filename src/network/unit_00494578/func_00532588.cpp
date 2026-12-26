/* Sends the synchronization-library message through the common packet sender. */
struct Obj;
extern "C" int func_00532310(signed char, Obj *, int, unsigned, unsigned, int, const char *);
extern "C" int func_00532588(void *session, int destination, int kind, int size, const void *payload) {
    return func_00532310(80, (Obj *)session, destination, 0, kind, size, (const char *)payload);
}
