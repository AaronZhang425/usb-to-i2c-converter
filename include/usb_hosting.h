/**
 * @file usb_hosting.h
 * @brief Lorem ipsum dolorem sit amet
 */

#ifndef USB_HOSTING_H
#define USB_HOSTING_H

extern uint8_t device_addresses[];
extern uint8_t num_usb_connected; 

extern struct deque *event_deque;

void usb_hosting_init();

#endif