/* libio (GNU iostream library, gcc 2000-10-03 snapshot): filebuf::overflow.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
extern "C" int _IO_file_overflow(void);

extern "C" int libio__filebuf__overflow(void)
{
    return _IO_file_overflow();
}
