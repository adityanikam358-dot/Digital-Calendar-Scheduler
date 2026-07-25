/* ============================================================
   calendar.h
   Date arithmetic and calendar-grid display.
   ============================================================ */

#ifndef CALENDAR_H
#define CALENDAR_H

int         isLeapYear(int year);
int         daysInMonth(int month, int year);
int         dayOfWeek(int day, int month, int year);
void        getToday(int *d, int *m, int *y);
int         isValidDate(int d, int m, int y);
const char *monthName(int m);

int         isHoliday(int d, int m, int y, char *nameOut);

void        printMonthCalendar(int month, int year);
void        viewCalendarMenu(void);

#endif /* CALENDAR_H */
