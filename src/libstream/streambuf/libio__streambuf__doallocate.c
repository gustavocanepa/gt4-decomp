/* libio (GNU iostream library, gcc 2000-10-03 snapshot): streambuf::doallocate.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
extern void _IO_default_doallocate(void);
void libio__streambuf__doallocate(void)
{
    _IO_default_doallocate();
}
