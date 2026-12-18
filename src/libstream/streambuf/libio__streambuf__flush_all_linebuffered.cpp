/* libio (GNU iostream library, gcc 2000-10-03 snapshot): streambuf::flush_all_linebuffered.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
extern void _IO_flush_all_linebuffered(void);

void libio__streambuf__flush_all_linebuffered(void)
{
    _IO_flush_all_linebuffered();
}
