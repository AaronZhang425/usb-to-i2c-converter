/**
 * @file bridging_event.h
 * @brief Lorem ipsum dolorem sit amet
 */

#ifndef BRIDING_EVENT_H
#define BRIDING_EVENT_H

struct bridging_event *new_event_cpy_data(
    const enum bridging_event_type event_type,
    const enum event_code event_code,
    const void *data_ptr,
    const size_t event_data_size
);

void destroy_event(struct bridging_event *event);

#endif