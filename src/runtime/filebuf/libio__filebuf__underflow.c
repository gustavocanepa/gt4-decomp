/* libio (GNU iostream library, gcc 2000-10-03 snapshot): filebuf::underflow.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
extern void _IO_file_underflow(void);
void libio__filebuf__underflow(void)
{
    _IO_file_underflow();
}
