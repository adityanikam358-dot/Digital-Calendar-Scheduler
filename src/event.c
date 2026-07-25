/* ============================================================
   event.c
   Generic console-input helpers, plus add / view / search /
   delete operations on the global events[] array.
   ============================================================ */

#include "../include/common.h"
#include "../include/event.h"
#include "../include/calendar.h"
#include "../include/file.h"

/* ---------- Generic input helpers (declared in common.h) ---------- */

void flushInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int readInt(const char *prompt, int minV, int maxV) {
    int val;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &val) == 1 && val >= minV && val <= maxV) {
            flushInput();
            return val;
        }
        printf("  Invalid input. Please enter a number between %d and %d.\n", minV, maxV);
        flushInput();
    }
}

void readLine(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';
    }
}

void toLowerStr(char *dst, const char *src) {
    int i = 0;
    for (; src[i]; i++) dst[i] = (char)tolower((unsigned char)src[i]);
    dst[i] = '\0';
}

/* ---------- Comparison / sorting ---------- */

int compareEvents(const Event *a, const Event *b) {
    if (a->year  != b->year)  return a->year  - b->year;
    if (a->month != b->month) return a->month - b->month;
    if (a->day   != b->day)   return a->day   - b->day;
    int ah = (a->hour < 0) ? 24 : a->hour;
    int bh = (b->hour < 0) ? 24 : b->hour;
    if (ah != bh) return ah - bh;
    return a->minute - b->minute;
}

void sortEvents(void) {
    for (int i = 0; i < eventCount - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < eventCount; j++) {
            if (compareEvents(&events[j], &events[minIdx]) < 0) minIdx = j;
        }
        if (minIdx != i) {
            Event tmp = events[i];
            events[i] = events[minIdx];
            events[minIdx] = tmp;
        }
    }
}

int hasEvent(int d, int m, int y) {
    for (int i = 0; i < eventCount; i++) {
        if (events[i].day == d && events[i].month == m && events[i].year == y)
            return 1;
    }
    return 0;
}

/* ---------- Display ---------- */

void printEvent(const Event *e, int index) {
    printf("--------------------------------------------\n");
    if (index >= 0) printf("#%d  ", index + 1);
    printf("%02d-%02d-%04d", e->day, e->month, e->year);
    if (e->hour >= 0) printf("  %02d:%02d", e->hour, e->minute);
    printf("\n");
    printf("Title : %s\n", e->title);
    if (strlen(e->description) > 0)
        printf("Notes : %s\n", e->description);
}

/* ---------- CRUD operations ---------- */

void addEvent(void) {
    if (eventCount >= MAX_EVENTS) {
        printf("Event storage is full (max %d events).\n", MAX_EVENTS);
        return;
    }

    Event e;
    memset(&e, 0, sizeof(Event));

    e.day   = readInt("Day (1-31): ", 1, 31);
    e.month = readInt("Month (1-12): ", 1, 12);
    e.year  = readInt("Year (e.g. 2026): ", 1970, 2200);

    if (!isValidDate(e.day, e.month, e.year)) {
        printf("That date does not exist. Event not added.\n");
        return;
    }

    int hasTime = readInt("Does this event have a specific time? (1=Yes, 0=No): ", 0, 1);
    if (hasTime) {
        e.hour   = readInt("Hour (0-23): ", 0, 23);
        e.minute = readInt("Minute (0-59): ", 0, 59);
    } else {
        e.hour   = -1;
        e.minute = 0;
    }

    readLine("Title: ", e.title, TITLE_LEN);
    readLine("Description (optional): ", e.description, DESC_LEN);

    events[eventCount++] = e;
    sortEvents();
    saveEvents();

    printf("\nEvent added successfully on %02d-%02d-%04d.\n", e.day, e.month, e.year);
}

void deleteEvent(void) {
    if (eventCount == 0) {
        printf("No events to delete.\n");
        return;
    }
    viewAllEvents();
    int idx = readInt("\nEnter the # of the event to delete (0 to cancel): ", 0, eventCount);
    if (idx == 0) {
        printf("Cancelled.\n");
        return;
    }
    idx--; /* convert to 0-based */
    for (int i = idx; i < eventCount - 1; i++) {
        events[i] = events[i + 1];
    }
    eventCount--;
    saveEvents();
    printf("Event deleted.\n");
}

void viewEventsOnDate(void) {
    int d = readInt("Day (1-31): ", 1, 31);
    int m = readInt("Month (1-12): ", 1, 12);
    int y = readInt("Year: ", 1970, 2200);

    int found = 0;
    char holName[NAME_LEN] = "";
    printf("\nEvents on %02d-%02d-%04d", d, m, y);
    if (isHoliday(d, m, y, holName)) printf("  (Holiday: %s)", holName);
    printf(":\n");

    for (int i = 0; i < eventCount; i++) {
        if (events[i].day == d && events[i].month == m && events[i].year == y) {
            printEvent(&events[i], i);
            found = 1;
        }
    }
    if (!found) printf("  No events found for this date.\n");
    printf("--------------------------------------------\n");
}

void viewUpcomingEvents(void) {
    int td, tm_, ty;
    getToday(&td, &tm_, &ty);
    Event todayMarker = { td, tm_, ty, -1, 0, "", "" };

    int found = 0;
    printf("\nUpcoming events (from today onward):\n");
    for (int i = 0; i < eventCount; i++) {
        if (compareEvents(&events[i], &todayMarker) >= 0) {
            printEvent(&events[i], i);
            found = 1;
        }
    }
    if (!found) printf("  No upcoming events.\n");
    printf("--------------------------------------------\n");
}

void viewAllEvents(void) {
    if (eventCount == 0) {
        printf("\nNo events stored yet.\n");
        return;
    }
    printf("\nAll events (%d total):\n", eventCount);
    for (int i = 0; i < eventCount; i++) {
        printEvent(&events[i], i);
    }
}

void searchEvents(void) {
    char keyword[TITLE_LEN];
    char keywordLower[TITLE_LEN];
    readLine("Enter keyword to search (title): ", keyword, TITLE_LEN);
    toLowerStr(keywordLower, keyword);

    int found = 0;
    printf("\nSearch results for \"%s\":\n", keyword);
    for (int i = 0; i < eventCount; i++) {
        char titleLower[TITLE_LEN];
        toLowerStr(titleLower, events[i].title);
        if (strstr(titleLower, keywordLower) != NULL) {
            printEvent(&events[i], i);
            found = 1;
        }
    }
    if (!found) printf("  No matching events found.\n");
}
