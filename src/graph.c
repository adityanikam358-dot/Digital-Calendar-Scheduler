/* ============================================================
   graph.c
   Simple ASCII bar-chart visualisation: number of events per
   month for a chosen year.
   ============================================================ */

#include "../include/common.h"
#include "../include/graph.h"
#include "../include/calendar.h"

void showEventsBarChart(void) {
    int year = readInt("Enter year to chart (e.g. 2026): ", 1970, 2200);

    int counts[12] = {0};
    for (int i = 0; i < eventCount; i++) {
        if (events[i].year == year) counts[events[i].month - 1]++;
    }

    int maxCount = 1;
    for (int i = 0; i < 12; i++) if (counts[i] > maxCount) maxCount = counts[i];

    /* Scale bars so the longest one is at most 40 characters wide */
    int scale = (maxCount > 40) ? (maxCount / 40 + 1) : 1;

    printf("\n========== Events per Month: %d ==========\n", year);
    for (int i = 0; i < 12; i++) {
        printf("%-10s| ", monthName(i + 1));
        int bars = counts[i] / scale;
        for (int b = 0; b < bars; b++) putchar('#');
        printf(" (%d)\n", counts[i]);
    }
    if (scale > 1) printf("\n(Each '#' represents %d event(s))\n", scale);
    printf("=============================================\n");
}
