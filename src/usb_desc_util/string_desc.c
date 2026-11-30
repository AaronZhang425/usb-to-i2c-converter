#include <stdlib.h>
#include <pico/stdlib.h>
#include <tusb.h>

#include "usb_desc_util/string_desc.h"

/**
 * 
 * WARING: THE WHEN THE ADDRESS OF A POINTER IN THE STACK IS PASSED TO THE 
 * ASNYC FUNCTIONS, IT MAY NOT EXIST WHEN IT IS WRITTEN TO
 * 
 * TODO: FIX UNREACHABLE MEMORY ISSUES
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 */

void get_full_string_desc_from_header(tuh_xfer_t *xfer) {
    uint8_t dev_addr = xfer->daddr;

    free(xfer->user_data);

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
    string_desc_header_meta_data_tuple[sizeof(string_index)] = lang_id;
    string_desc_header_meta_data_tuple[sizeof(string_index) + sizeof(lang_id)] = callback;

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

int get_str_desc_sync(uint8_t dev_addr) {
    return 0;

}