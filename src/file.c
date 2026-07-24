/* ============================================================
   file.c
   Handles all disk persistence:
     - data/events.dat    (binary, array of struct Event)
     - data/holidays.dat  (plain text, "dd mm yyyy Name")
                           yyyy = 0 means "recurs every year"
   ============================================================ */

#include "../include/common.h"
#include "../include/file.h"

/* ---------- Events (binary file) ---------- */

void loadEvents(void) {
    FILE *fp = fopen(EVENTS_FILE, "rb");
    eventCount = 0;
    if (!fp) return;                 /* first run: no file yet */

    Event e;
    while (eventCount < MAX_EVENTS && fread(&e, sizeof(Event), 1, fp) == 1) {
        events[eventCount++] = e;
    }
    fclose(fp);
}

void saveEvents(void) {
    FILE *fp = fopen(EVENTS_FILE, "wb");
    if (!fp) {
        printf("Warning: could not write to %s (check that the 'data' folder exists).\n", EVENTS_FILE);
        return;
    }
    fwrite(events, sizeof(Event), eventCount, fp);
    fclose(fp);
}

/* ---------- Holidays (text file) ---------- */

static void writeDefaultHolidaysFile(void) {
    FILE *fp = fopen(HOLIDAYS_FILE, "w");
    if (!fp) return;
    /* year = 0 means the holiday repeats every year on that day/month */
    fprintf(fp, "1 1 0 New Year's Day\n");
    fprintf(fp, "1 5 0 Labour Day\n");
    fprintf(fp, "25 12 0 Christmas Day\n");
    fclose(fp);
}

void loadHolidays(void) {
    FILE *fp = fopen(HOLIDAYS_FILE, "r");
    if (!fp) {
        /* No holiday file yet: create a small default one so the
           calendar has something meaningful to mark. */
        writeDefaultHolidaysFile();
        fp = fopen(HOLIDAYS_FILE, "r");
        if (!fp) return;
    }

    holidayCount = 0;
    char line[256];
    while (holidayCount < MAX_HOLIDAYS && fgets(line, sizeof(line), fp)) {
        int d, m, y, consumed = 0;
        if (sscanf(line, "%d %d %d %n", &d, &m, &y, &consumed) == 3) {
            Holiday h;
            h.day = d;
            h.month = m;
            h.year = y;

            /* remainder of the line (after the 3 numbers) is the name */
            char *namePart = line + consumed;
            /* strip trailing newline */
            size_t len = strlen(namePart);
            while (len > 0 && (namePart[len - 1] == '\n' || namePart[len - 1] == '\r')) {
                namePart[--len] = '\0';
            }
            strncpy(h.name, namePart, NAME_LEN - 1);
            h.name[NAME_LEN - 1] = '\0';

            holidays[holidayCount++] = h;
        }
    }
    fclose(fp);
}
