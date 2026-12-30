/**
 * @file string_desc.c
 * @brief Lorem ipsum dolorem sit amet
 */

#include <stdlib.h>
#include <pico/stdlib.h>
#include <tusb.h>

#include "usb_desc_util/string_desc.h"

// The size of the string index is 1 byte
#define STRING_INDEX_SIZE 1

// The size of the lang id in a string is 2 bytes
#define LANG_ID_SIZE 2

/**
 * 
 * WARING: THE WHEN THE ADDRESS OF A POINTER IN THE STACK IS PASSED TO THE 
 * ASNYC FUNCTIONS, IT MAY NOT EXIST WHEN IT IS WRITTEN TO
 * 
 * TODO: FIX UNREACHABLE MEMORY ISSUES.
 * TODO: ALSO CHECK POINTER ARITHMETIC AND COPYING
 * 
 * 
 * 
 * 
 * 
 * 
 */

static void get_full_string_desc_from_header(tuh_xfer_t *xfer) {
    if (xfer->result != XFER_RESULT_SUCCESS) {
        printf("Failled to get string descriptor header");
        return;

    }

    uint8_t *string_header_buffer = xfer->buffer;

    uint8_t *full_string_desc = calloc(1, xfer->buffer[0]);

    if (!full_string_desc) {
        printf("Cannot allocate memory for full string descriptor");
        return;

    }

    void (*callback)(tuh_xfer_t *);

    memcpy(&callback, string_header_buffer - sizeof(callback), sizeof(callback));

    if (!callback) {
        printf("Callback must be non-null");
        return;
    }

    uint8_t string_index = *(
        string_header_buffer
        - LANG_ID_SIZE
        - STRING_INDEX_SIZE
        - sizeof(void *(tuh_xfer_t))
    );

    uint16_t lang_id = *(
        string_header_buffer
        - STRING_INDEX_SIZE
        - sizeof(void *(tuh_xfer_t))
    );


    uint8_t dev_addr = xfer->daddr;

    if (
        !tuh_descriptor_get_string(
            dev_addr,
            string_index,
            lang_id,
            full_string_desc,
            string_header_buffer[0],
            callback,
            (uintptr_t) full_string_desc
        )
    ) {
        printf("Could not get full string descriptor");

    }

    free((void *) xfer->user_data);

}


int get_str_desc_async(
    uint8_t dev_addr,
    uint8_t string_index,
    uint16_t lang_id,
    void (*callback)(tuh_xfer_t *xfer)
) {
    if (!callback) {
        return -1;
    }

    // String header is 2 bytes long
    uint8_t *string_desc_header_meta_data_tuple = calloc(
        1,
        (
            STRING_HEADER_SIZE
            + sizeof(string_index)
            + sizeof(lang_id)
            + sizeof(callback)
        )
    );

    if (!string_desc_header_meta_data_tuple) {
        return -1;

    }

    string_desc_header_meta_data_tuple[0] = string_index;
    // string_desc_header_meta_data_tuple[sizeof(string_index)] = lang_id;
    memcpy(
        string_desc_header_meta_data_tuple+ sizeof(string_index),
        &lang_id,
        sizeof(lang_id)
    );
    
    memcpy(
        string_desc_header_meta_data_tuple + sizeof(string_index) + sizeof(lang_id),
        &lang_id,
        sizeof(lang_id)
    );

    // string_desc_header_meta_data_tuple[sizeof(string_index) + sizeof(lang_id)] = callback;

    if (
        !tuh_descriptor_get_string(
            dev_addr,
            string_index,
            lang_id,
            (
                string_desc_header_meta_data_tuple
                + sizeof(string_index)
                + sizeof(lang_id)
                + sizeof(callback)
            ),
            STRING_HEADER_SIZE,
            get_full_string_desc_from_header,
            (uintptr_t) string_desc_header_meta_data_tuple
        )
    ) {
        return -1;

    }

    return 0;

}

int get_str_desc_sync(
    uint8_t dev_addr,
    uint8_t string_index,
    uint16_t lang_id,
    uint8_t **buffer
) {
    if (!buffer) {
        return -1;

    }

    uint8_t initial_request[2];

    return 0;

}