/**
 * @file usb_transfer.h
 * @brief Lorem ipsum dolorem sit amet
 */

#ifndef USB_TRANSFER_H
#define USB_TRANSFER_H

#define USB_DEV_DESC_TYPE 0x01
#define USB_CONFIG_DESC_TYPE 0x02
#define USB_STRING_DESC_TYPE 0x03
#define USB_INTERFACE_DESC_TYPE 0x04
#define USB_ENDPOINT_DESC_TYPE 0x05

int control_transfer(
    uint8_t dev_addr,
    uint8_t bRequest,
    uint8_t wValue,
    uint16_t wIndex, 
    uint16_t length,
    void (*callback)(tuh_xfer_t *xfer)
);

#endif