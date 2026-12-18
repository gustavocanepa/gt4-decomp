/* libio (GNU iostream library, gcc 2000-10-03 snapshot): filebuf::sys_close.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
extern void _IO_file_close(void);
void libio__filebuf__sys_close(void)
{
    _IO_file_close();
}
