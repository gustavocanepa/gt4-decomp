/* libio (GNU iostream library, gcc 2000-10-03 snapshot): filebuf::attach.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
extern void _IO_file_attach(void);
void libio__filebuf__attach(void)
{
    _IO_file_attach();
}
