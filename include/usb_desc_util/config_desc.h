/**
 * @file config_desc.h
 * @brief Lorem ipsum dolrem sit amet
 */

#ifndef CONFIG_DESC_H
#define CONFIG_DESC_H

void destroy_config_desc(tusb_desc_configuration_t *config_desc);
int get_config_desc_header_async(
    uint8_t dev_addr,
    uint8_t get_config_index,
    void (*callback)(tuh_xfer_t *xfer)
);
int get_full_config_desc_block_async(
    uint8_t dev_addr,
    uint8_t get_config_index,
    void (*callback)(tuh_xfer_t xfer)
);
int get_config_desc_header_sync(
    uint8_t dev_addr,
    tusb_desc_configuration_t **config_desc_buffer,
    uint8_t get_config_index
);
int get_config_desc_block_sync(
    uint8_t dev_addr,
    uint8_t **config_block_buffer,
    uint8_t get_config_index
);

#endif