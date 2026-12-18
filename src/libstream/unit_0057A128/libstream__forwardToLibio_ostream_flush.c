/* libio (GNU iostream library, gcc 2000-10-03 snapshot): flush.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
extern void libio__ostream__flush(void);
void libstream__forwardToLibio_ostream_flush(void)
{
    libio__ostream__flush();
}
