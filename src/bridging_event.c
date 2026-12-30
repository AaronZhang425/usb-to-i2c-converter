#include <stdint.h>
#include <string.h>
#include <stdlib.h>

#include "bridging_event.h"
#include "bridging_event_defs.h"

/**
 * Allocate a new event by copying the data passed
 * 
 * @param[in] event_data_type The data type of the event
 * @param[in] data_ptr Pointer to the data to copy into the heap
 * @param[in] event_data_size Size of the data to copy into the heap
 */
struct bridging_event *new_event_cpy_data(
    const enum bridging_event_type event_type,
    const enum event_code event_code,
    const void *data_ptr,
    const size_t event_data_size
) {
    // Allocate the event
    struct bridging_event *new_event = calloc(1, sizeof(struct bridging_event));

    if (!new_event) {
        return NULL;

    }

    // Allocate the data
    void *data_copy = calloc(1, event_data_size);

    if (!data_copy) {
        free(new_event);
        return NULL;

    }

    // Copy the data
    memcpy(data_copy, data_ptr, event_data_size);

    // Assign event data pointer to the data copy
    new_event->event_data = data_copy;
    new_event->event_data_size = event_data_size;
    new_event->event_type = event_type;
    new_event->event_code = event_code;

    return new_event;

}

void destroy_event(struct bridging_event *event) {
    // Free the data copy
    free(event->event_data);
    // Free the event
    free(event);

}