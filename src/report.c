/* ============================================================
   report.c
   Summary statistics and a day-by-day monthly report.
   ============================================================ */

#include "../include/common.h"
#include "../include/report.h"
#include "../include/calendar.h"
#include "../include/event.h"

void showSummaryReport(void) {
    int td, tm_, ty;
    getToday(&td, &tm_, &ty);

    int upcoming = 0, past = 0, thisMonth = 0;
    Event todayMarker = { td, tm_, ty, -1, 0, "", "" };

    /* Find the day with the most events (busiest day) */
    int busiestIdx = -1, busiestCount = 0;

    for (int i = 0; i < eventCount; i++) {
        if (compareEvents(&events[i], &todayMarker) >= 0) upcoming++;
        else past++;

        if (events[i].month == tm_ && events[i].year == ty) thisMonth++;

        int count = 0;
        for (int j = 0; j < eventCount; j++) {
            if (events[j].day == events[i].day &&
                events[j].month == events[i].month &&
                events[j].year == events[i].year) count++;
        }
        if (count > busiestCount) {
            busiestCount = count;
            busiestIdx = i;
        }
    }

    printf("\n================ SUMMARY REPORT ================\n");
    printf("Total events stored     : %d\n", eventCount);
    printf("Upcoming (today onward)  : %d\n", upcoming);
    printf("Past events              : %d\n", past);
    printf("Events this month (%s) : %d\n", monthName(tm_), thisMonth);
    printf("Holidays loaded          : %d\n", holidayCount);

    if (busiestIdx >= 0 && busiestCount > 1) {
        printf("Busiest day              : %02d-%02d-%04d (%d events)\n",
               events[busiestIdx].day, events[busiestIdx].month,
               events[busiestIdx].year, busiestCount);
    }
    printf("==================================================\n");
}

void showMonthlyReport(void) {
    int month = readInt("Month (1-12): ", 1, 12);
    int year  = readInt("Year (e.g. 2026): ", 1970, 2200);

    int total = daysInMonth(month, year);
    if (total == 0) {
        printf("Invalid month/year.\n");
        return;
    }

    printf("\n========= Monthly Report: %s %d =========\n", monthName(month), year);

    int monthTotal = 0;
    for (int d = 1; d <= total; d++) {
        int count = 0;
        for (int i = 0; i < eventCount; i++) {
            if (events[i].day == d && events[i].month == month && events[i].year == year)
                count++;
        }
        char holName[NAME_LEN] = "";
        int isHol = isHoliday(d, month, year, holName);

        if (count > 0 || isHol) {
            printf("  %02d-%02d-%04d : %d event(s)", d, month, year, count);
            if (isHol) printf("   [Holiday: %s]", holName);
            printf("\n");
        }
        monthTotal += count;
    }

    printf("--------------------------------------------------\n");
    printf("Total events this month: %d\n", monthTotal);
    printf("====================================================\n");
}
