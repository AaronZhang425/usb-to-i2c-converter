/**
 * @file usb_transfer.c
 * @brief Lorem ipsum dolorem sit amet
 */

#include <stdlib.h>
#include <pico/stdlib.h>
#include <tusb.h>

#include "usb_desc_util/usb_transfer.h"

/**
 * TODO: ALSO CHECK POINTER ARITHMETIC AND COPYING
 */

int control_transfer(
    uint8_t dev_addr,
    uint8_t bRequest,
    uint8_t wValue,
    uint16_t wIndex, 
    uint16_t length,
    void (*callback)(tuh_xfer_t *xfer)
) {
    // Contains both the buffer and the control request setup and the transfer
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

    request_setup->bRequest = bRequest;
    request_setup->wValue = wValue;
    request_setup->wIndex = wIndex;
    request_setup->wLength = length;

    tuh_xfer_t *xfer_request; 
    memcpy(&xfer_request, buffer_and_metadata + sizeof(tusb_control_request_t), sizeof(tuh_xfer_t *));


    xfer_request->daddr = dev_addr;
    xfer_request->ep_addr = 0;
    xfer_request->setup = request_setup;
    xfer_request->buffer = (
        buffer_and_metadata
        + sizeof(tusb_control_request_t)
        + sizeof(tuh_xfer_t)
    );

    // Set user_data to the original pointer to all the allocated data to 
    // ensure easy clean up later
    xfer_request->complete_cb = callback;
    xfer_request->user_data = (uintptr_t) buffer_and_metadata;

    tuh_control_xfer(xfer_request);

    return 0;

}

