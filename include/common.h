/* ============================================================
   common.h
   Shared includes, constants, data structures and global
   arrays used across the whole project.
   ============================================================ */

#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

/* ---------- Limits ---------- */
#define MAX_EVENTS      500
#define MAX_HOLIDAYS    100
#define TITLE_LEN       60
#define DESC_LEN        200
#define NAME_LEN        60

/* ---------- File paths (relative to project root) ---------- */
#define EVENTS_FILE     "data/events.dat"
#define HOLIDAYS_FILE   "data/holidays.dat"

/* ---------- Data structures ---------- */

typedef struct {
    int  day;
    int  month;
    int  year;
    int  hour;                   /* 0-23, -1 = no specific time   */
    int  minute;                 /* 0-59                          */
    char title[TITLE_LEN];
    char description[DESC_LEN];
} Event;

typedef struct {
    int  day;
    int  month;
    int  year;                   /* 0 = recurs every year         */
    char name[NAME_LEN];
} Holiday;

/* ---------- Global state (defined in main.c) ---------- */
extern Event   events[MAX_EVENTS];
extern int     eventCount;

extern Holiday holidays[MAX_HOLIDAYS];
extern int     holidayCount;

/* ---------- Generic input helpers (defined in event.c) ---------- */
void  flushInput(void);
int   readInt(const char *prompt, int minV, int maxV);
void  readLine(const char *prompt, char *buffer, int size);
void  toLowerStr(char *dst, const char *src);

#endif /* COMMON_H */
