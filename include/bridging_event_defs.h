/**
 * @file briding_event_defs.h 
 * @brief Defines various kinds of events
 */

#ifndef BRIDING_EVENT_DEFS_H
#define BRIDING_EVENT_DEFS_H

#include <stdint.h>

// Events originating from or to the bridge or device
enum bridging_event_type : uint8_t {
    BRIDGE = 0,
    DEVICE = 1
};

enum event_code : uint8_t {
    // bridge event codes
    INIT_NEW_HOST = 0,
    GET_MAX_USB_DEV = 1,
    POLL_EVENT_DEQUE = 2,
    // device event codes
    NEW_USB_ADDR = 0,
    USB_ADDR_RELEASE_EVENT = 1,
    USB_DEVICE_FOWARD_DATA = 2
};

// TODO: Include actual type and event origin
struct bridging_event {
    size_t event_data_size;
    void* event_data;
    enum bridging_event_type event_type;
    enum event_code event_code;
};

#endif