/* Open a stream; the worker returns the stream handle. */
struct StreamCommand;
extern char D_0086F800[];
extern int func_00550B88(struct StreamCommand *, int, int, int, int, const char *);
int func_00550D28(int offset, int limit, int mode, const char *path) {
    return func_00550B88((struct StreamCommand *)D_0086F800, 3, offset, limit, mode, path);
}
