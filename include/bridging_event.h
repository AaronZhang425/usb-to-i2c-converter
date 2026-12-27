/***********************************

EVENT ORIGINS DEFINITIONS

***********************************/

// Originates solely from the bridge; not propogated from devices
// (e.g. host initilization, list all connected devices)
#define FROM_BRIDGE 0

// Event originating from the devices
// (e.g. new device, device unplugged, mouse report)
#define FROM_DEVICES 1

/***********************************

EVENTS ORIGINATING FROM BRIDGE

***********************************/

// Empty for now
#define INIT_NEW_HOST 0
#define GET_MAX_USB_DEV 1
#define POLL_EVENT_DEQUE 2

/***********************************

EVENTS ORIGINATING FROM DEVICES

***********************************/

// Will resort these later
#define NEW_USB_ADDR 0
#define USB_ADDR_RELEASE_EVENT 1
// #define MAX_USB_DEVICES_EVENT 2
// #define USB_MOUSE_EVENT 3

// TODO: Include actual type and event origin
struct bridging_event {
    size_t event_data_size;
    void* event_data;
    uint8_t event_type;
};

struct bridging_event *new_event_cpy_data(
    const uint8_t event_data_type,
    const void *data_ptr,
    const size_t event_data_size
);

void destroy_event(struct bridging_event *event);