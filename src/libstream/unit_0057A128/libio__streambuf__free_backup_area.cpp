/* libio (GNU iostream library, gcc 2000-10-03 snapshot): streambuf::free_backup_area.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
extern void _IO_free_backup_area(void);

void libio__streambuf__free_backup_area(void)
{
    _IO_free_backup_area();
}
