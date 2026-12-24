/* NOT MATCHING: 7 of 29 instructions differ (reported by contributor). Not part of the build. */
/* Reads a file from the menu directory: builds the path "menu/<dir>/<file>", where <dir> is
 * "common" when `common` is set and otherwise the directory of the current language, and returns
 * the file data loaded from it. */
struct FileData {
    int err;
    int pad4[3];
    void *data;
    int pad14[3];
};

extern "C" const char *func_0048EDA0(unsigned int locale);
extern "C" int func_0057DA20(char *buf, const char *fmt, ...);
extern "C" FileData func_004AE230(const char *path, int mode);
extern unsigned int PDISTD__LOCALE;
extern char D_006A3CD0[]; /* "menu/%s/%s" */
extern char D_006A3CE0[]; /* "common" */

extern "C" FileData func_003EC2B8(const char *file, bool common)
{
    char path[0x40];
    const char *dir;
    if (common)
        dir = D_006A3CE0;
    else
        dir = func_0048EDA0(PDISTD__LOCALE);
    func_0057DA20(path, D_006A3CD0, dir, file);
    return func_004AE230(path, 1);
}
