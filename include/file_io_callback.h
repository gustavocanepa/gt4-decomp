#ifndef GT4_FILE_IO_CALLBACK_H
#define GT4_FILE_IO_CALLBACK_H

typedef void (*FileIOCallback)(void *argument);
typedef struct FileIOCallbackState {
    FileIOCallback callback;
    void *argument;
} FileIOCallbackState;
typedef char FileIOCallbackStateSizeCheck[sizeof(FileIOCallbackState) == 8 ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif
extern FileIOCallbackState D_00889A40;
extern void *D_00889A80;
FileIOCallback func_005B2808(FileIOCallback callback, void *argument);
#ifdef __cplusplus
}
#endif
#endif
