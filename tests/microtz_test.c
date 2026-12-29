/* Run from the repository root. On POSIX, mktime() uses the host time zone.
 * cc -std=c99 -Isrc/c src/c/microtz.c tests/microtz_test.c -o test_microtz
 * TZ=UTC ./test_microtz
 */
#include "microtz.h"
#include <stdio.h>

static int check(const microtz_info *zone, const char *utc, time_t timestamp, int expected) {
    int actual = microtz_offset(zone, timestamp);
    if (actual == expected) return 0;
    printf("%s at %s UTC: expected %d min, got %d min\n", zone->name, utc, expected, actual);
    return 1;
}

int main(void) {
    const microtz_info sydney = microtz_parse("AEST-10AEDT,M10.1.0,M4.1.0/3");
    const microtz_info pacific = microtz_parse("PST8PDT,M3.2.0,M11.1.0");
    const microtz_info india = microtz_parse("IST-5:30");
    int failures = 0;

    /* Australia/Sydney, including the seconds immediately before and at each change. */
    failures += check(&sydney, "2026-01-15 00:00:00", 1768435200, 660);
    failures += check(&sydney, "2026-04-04 15:59:59", 1775318399, 660);
    failures += check(&sydney, "2026-04-04 16:00:00", 1775318400, 600);
    failures += check(&sydney, "2026-07-15 00:00:00", 1784073600, 600);
    failures += check(&sydney, "2026-10-03 15:59:59", 1791043199, 600);
    failures += check(&sydney, "2026-10-03 16:00:00", 1791043200, 660);

    /* America/Los_Angeles and Asia/Kolkata controls. */
    failures += check(&pacific, "2026-03-08 09:59:59", 1772963999, -480);
    failures += check(&pacific, "2026-03-08 10:00:00", 1772964000, -420);
    failures += check(&pacific, "2026-11-01 08:59:59", 1793523599, -420);
    failures += check(&pacific, "2026-11-01 09:00:00", 1793523600, -480);
    failures += check(&india, "2026-01-15 00:00:00", 1768435200, 330);
    return failures != 0;
}
