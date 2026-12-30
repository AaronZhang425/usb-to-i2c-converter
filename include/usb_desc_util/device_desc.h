/**
 * @file device_desc.h
 * @brief Lorem ipsum dolorem sit amet
 */

#ifndef DEVICE_DESC_H
#define DEVICE_DESC_H

void destroy_dev_desc(tusb_desc_device_t *dev_desc);
int get_dev_desc_async(
    uint8_t dev_addr,
    void (*callback)(tuh_xfer_t *xfer)
);
int get_dev_desc_sync(uint8_t dev_addr, tusb_desc_device_t **dev_desc_buffer);

#endif