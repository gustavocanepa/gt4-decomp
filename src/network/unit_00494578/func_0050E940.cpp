// Provisional file metadata shared by the online file operations.
// 004FD660 formats the filename with a 0x80-byte bound. 004FD778 saves
// the first 0xAC bytes of the reply for 004FD9B0 to copy into this request.
struct FileMetadata {
    char filename[0x80];
    char attributes[0x2C];
};

struct UploadRequest {
    FileMetadata metadata;
    const char *data;
    int size;
    char requestTag[21];
};

struct Chunk;
struct Session;
typedef int (*ChunkCallback)(Chunk *, Session *);

extern int D_0064A308, D_0064A30C;
extern const char *D_006D622C;
extern int D_006D6230;

// Parallel callback and context slots, indexed here from the upload entry.
// 0050E9D0 registers the next pair, consumed by 00513C98.
extern ChunkCallback D_008A0560[];
extern Session *D_008A0338[];
extern "C" int func_0050B460(int, int, int, UploadRequest *) throw();

extern "C" int func_0050E940(UploadRequest *request, ChunkCallback callback, Session *session) {
    // 004F0A20 generates this tag so 004F0B08 can identify the reply.
    request->requestTag[20] = 0;
    if (D_0064A308 != 1)
        return -15;
    if (!D_0064A30C)
        return -16;

    // 00513BC0 reads chunks of up to 0x1D0 bytes and calls back with
    // the session. Both the buffer and session must outlive the upload.
    D_006D622C = request->data;
    D_008A0560[0] = callback;
    D_008A0338[0] = session;
    D_006D6230 = request->size;
    return func_0050B460(1, 0xA7, sizeof(*request), request) ? -5 : 0;
}
