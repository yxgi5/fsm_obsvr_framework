#ifndef OBSERVER_H
#define OBSERVER_H

#include <stdbool.h>
#include "event.h"

#define MAX_OBSERVERS 8

typedef bool (*observer_cb_t)(const event_t *e);

void observer_init(void);
void observer_register(observer_cb_t cb);
void observer_notify_all(const event_t *e);

#endif
