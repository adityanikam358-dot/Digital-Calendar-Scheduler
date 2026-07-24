/* ============================================================
   main.c
   Entry point: defines the global data arrays declared in
   common.h and drives the top-level menu.
   ============================================================ */

#include "../include/common.h"
#include "../include/calendar.h"
#include "../include/event.h"
#include "../include/report.h"
#include "../include/graph.h"
#include "../include/file.h"

/* ---------- Global data (declared extern in common.h) ---------- */
Event   events[MAX_EVENTS];
int     eventCount = 0;

Holiday holidays[MAX_HOLIDAYS];
int     holidayCount = 0;

/* ---------- Menu ---------- */

static void printMenu(void) {
    printf("\n==============================================\n");
    printf("        DIGITAL CALENDAR & SCHEDULER\n");
    printf("==============================================\n");
    printf(" 1. View Month Calendar\n");
    printf(" 2. Add Event / Reminder\n");
    printf(" 3. View Events on a Specific Date\n");
    printf(" 4. View Upcoming Events\n");
    printf(" 5. View All Events\n");
    printf(" 6. Search Events by Keyword\n");
    printf(" 7. Delete an Event\n");
    printf(" 8. Monthly Summary Report\n");
    printf(" 9. Summary / Statistics Report\n");
    printf("10. Yearly Events Bar Chart\n");
    printf("11. Exit\n");
    printf("==============================================\n");
}

int main(void) {
    loadEvents();
    loadHolidays();
    sortEvents();

    int choice;
    do {
        printMenu();
        choice = readInt("Choose an option (1-11): ", 1, 11);

        switch (choice) {
            case 1:  viewCalendarMenu();   break;
            case 2:  addEvent();           break;
            case 3:  viewEventsOnDate();   break;
            case 4:  viewUpcomingEvents(); break;
            case 5:  viewAllEvents();      break;
            case 6:  searchEvents();       break;
            case 7:  deleteEvent();        break;
            case 8:  showMonthlyReport();  break;
            case 9:  showSummaryReport();  break;
            case 10: showEventsBarChart(); break;
            case 11: printf("\nGoodbye!\n"); break;
        }
    } while (choice != 11);

    return 0;
}
