/* libio (GNU iostream library, gcc 2000-10-03 snapshot): filebuf::sys_seek.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
extern void _IO_file_seek(void);
void libio__filebuf__sys_seek(void)
{
    _IO_file_seek();
}
