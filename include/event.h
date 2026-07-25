/* ============================================================
   event.h
   Add / view / search / delete events.
   ============================================================ */

#ifndef EVENT_H
#define EVENT_H

#include "common.h"

int  compareEvents(const Event *a, const Event *b);
void sortEvents(void);
int  hasEvent(int d, int m, int y);

void addEvent(void);
void deleteEvent(void);
void viewEventsOnDate(void);
void viewUpcomingEvents(void);
void viewAllEvents(void);
void searchEvents(void);

void printEvent(const Event *e, int index);

#endif /* EVENT_H */
