/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Day number (days since the Julian epoch, as built by func_005797A8) -> Gregorian date.
 * Splits the day count into 400-year eras, centuries and 4-year cycles, finds the year in the
 * cycle with func_00579708 over D_006CC718 (day offsets of the years in a 4-year cycle), then
 * the month over D_006CC728 (cumulative month starts, 13 entries per row, row 1 for leap years).
 * Returns { year, month 1-12, day 1-31 }. */
struct Date { short year; unsigned char month, day; };
extern const unsigned short D_006CC718[];
extern const unsigned short D_006CC728[];
extern "C" int func_00579708(int key, const unsigned short *table, int hi);

extern "C" Date func_00579898(int days)
{
    Date d;
    days -= 1721425;
    int era = days / 146097;
    int r = days % 146097;
    int century = r / 36524;
    r %= 36524;
    if (century == 4) {
        century = 3;
        r = 36524;
    }
    int quad = r / 1461;
    int n = r % 1461;
    int y = func_00579708(n, D_006CC718, 5);
    d.year = y + 1 + (quad + (century + era * 4) * 25) * 4;
    days = n - D_006CC718[y];
    int lastOfCycle = y == 3;
    int lastOfEra = century == 3;
    int leap = quad == 24 ? (lastOfCycle & lastOfEra) : lastOfCycle;
    int m = func_00579708(days, &D_006CC728[leap * 13], 13);
    d.month = m + 1;
    days -= D_006CC728[leap * 13 + m];
    d.day = days + 1;
    return d;
}
