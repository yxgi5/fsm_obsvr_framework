#include "observer.h"
#include <string.h>

static observer_cb_t observers[MAX_OBSERVERS] = {0};


void observer_init(void)
{
    memset(observers, 0, sizeof(observers));
}


void observer_register(observer_cb_t cb)
{
    for (int i = 0; i < MAX_OBSERVERS; i++) {
        if (observers[i] == NULL) {
            observers[i] = cb;
            return;
        }
    }
}

void observer_notify_all(const event_t *e)
{
    for (int i = 0; i < MAX_OBSERVERS; i++) {
        if (observers[i])
            observers[i](e);
    }
}
