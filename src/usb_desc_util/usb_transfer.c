#include <stdlib.h>
#include <pico/stdlib.h>
#include <tusb.h>
// #include <stdint.h>

#include "usb_desc_util/usb_transfer.h"

int control_transfer(
    uint8_t dev_addr,
    uint8_t bRequest,
    uint8_t wValue,
    uint16_t wIndex, 
    uint16_t length,
    void (*callback)(tuh_xfer_t *xfer)
) {
    uint8_t *buffer_and_metadata = calloc(
        1,
        length + sizeof(tusb_control_request_t) + sizeof(tuh_xfer_t)
    );

    if (!buffer_and_metadata) {
        return -1;

    }

    tusb_control_request_t *request_setup = (
        (tusb_control_request_t *) buffer_and_metadata
    );

    request_setup->bmRequestType_bit.recipient = TUSB_REQ_RCPT_DEVICE;
    request_setup->bmRequestType_bit.type = TUSB_REQ_TYPE_STANDARD;
    request_setup->bmRequestType_bit.recipient = TUSB_DIR_IN;

    return 0;

}

