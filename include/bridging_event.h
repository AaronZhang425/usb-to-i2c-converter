#ifndef BRIDING_EVENT_H
#define BRIDING_EVENT_H

// Events originating from or to the bridge or device
enum bridging_event_type : uint8_t {
    BRIDGE = 0,
    DEVICE = 1
};

// Bridge event codes
// enum bridge_event_code : uint8_t {
//     INIT_NEW_HOST = 0,
//     GET_MAX_USB_DEV = 1,
//     POLL_EVENT_DEQUE = 2
// };

/***********************************

DEVICE EVENT CODES

***********************************/
// enum device_event_code : uint8_t {
//     NEW_USB_ADDR = 0,
//     USB_ADDR_RELEASE_EVENT = 1,
//     FOWARD_DATA_TO_USB = 2
// };

enum event_code : uint8_t {
    // bridge evnet codes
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

// typedef union {
//     enum bridge_event_code bridge_code;
//     enum device_event_code device_code;   
// } event_code_t;

struct bridging_event *new_event_cpy_data(
    const enum bridging_event_type event_type,
    const enum event_code event_code,
    const void *data_ptr,
    const size_t event_data_size
);

void destroy_event(struct bridging_event *event);

#endif