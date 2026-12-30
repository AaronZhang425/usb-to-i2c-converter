/**
 * @file i2c_slave_util.c
 * @brief Lorem ipsum dolorem sit amet
 */

#include <pico/stdlib.h>
#include <pico/i2c_slave.h>
#include <tusb.h>

#include "i2c_slave_util.h"
#include "i2c_host_commands.h"
#include "tusb_config.h"
#include "usb_hosting.h"
#include "deque.h"
#include "bridging_event.h"

// Represents the command from the host
uint8_t host_command;

// Represents the argument of the host command
uint8_t hcmd_arg;

static uint8_t i2c_buffer[DEFAULT_BUFFER_SIZE];

static int new_host_handler(
    uint8_t *buffer,
    const uint8_t max_bytes_written
) {
    // The number of bytes written will match the number of addresses written
    uint8_t bytes_written = 0;

    // Copy device addresses to the buffer
    for (
        uint8_t index = 0;
        (
            index < CFG_TUH_DEVICE_MAX 
            && bytes_written < num_usb_connected
            && bytes_written < max_bytes_written
        );
        index++
    ) {
        if (device_addresses[index]) {
            buffer[bytes_written] = device_addresses[index];
            bytes_written++;

        }

    }

    return bytes_written;

}

static int get_usb_dev_desc_handler(
    uint8_t *buffer,
    const uint8_t max_bytes_written
) {

}

static int get_usb_config_desc_handler(
    uint8_t *buffer,
    const uint8_t max_bytes_written
) {

}

static int get_max_usb_dev_handler(
    uint8_t *buffer,
    const uint8_t max_bytes_written
) {

}

static int poll_usb_event_handler(
    uint8_t *buffer,
    const uint8_t max_bytes_written
) {

}
/**
 * @brief Handles a master attempting to read data from the Pi Pico
 * 
 * @param[in] i2c The I2C bus hardware controller handling the communication
 */
static void read_from_slave_handler(i2c_inst_t *i2c) {
    i2c_buffer[0] = host_command;
    uint16_t used_buffer_size = 1;

    switch (host_command) {
        // case HCMD_NEW_I2C_HOST: // A new host is attached and needs to init
        //     used_buffer_size += new_host_handler(
        //         &i2c_buffer[used_buffer_size],
        //         DEFAULT_BUFFER_SIZE - used_buffer_size
        //     );

        //     break;


        // case HCMD_GET_MAX_USB_DEV:
        //     used_buffer_size += get_max_usb_dev_handler(
        //         &i2c_buffer[used_buffer_size],
        //         DEFAULT_BUFFER_SIZE - used_buffer_size
        //     );

        //     break;

        // case HCMD_POLL_EVENTS:
        //     used_buffer_size += poll_usb_event_handler(
        //         &i2c_buffer[used_buffer_size],
        //         DEFAULT_BUFFER_SIZE - used_buffer_size
        //     );

        //     break;

        default:
            return;
        
    }

    // send buffer
    i2c_write_raw_blocking(i2c, i2c_buffer, used_buffer_size);

}

/**
 * @brief Handles the I2C master writing data to the Pi Pico I2C slave
 * 
 * @param[in] i2c The I2C bus hardware controller handling the communication
 */
static void write_to_slave_handler(i2c_inst_t *i2c) {
    host_command = i2c_read_byte_raw(i2c);
    hcmd_arg = i2c_read_byte_raw(i2c);

}

/** 
 * @brief Callback for Pi Pico to use to respond to an I2C master as a slave.
 * 
 * @param[in] i2c The I2C bus hardware controller
 * @param[in] event The type of the communication the master is doing
 */
static void i2c_slave_handler(i2c_inst_t *i2c, i2c_slave_event_t event) {
    switch (event) {
        case I2C_SLAVE_RECEIVE:
            read_from_slave_handler(i2c);
            break;
        
        case I2C_SLAVE_REQUEST:
            write_to_slave_handler(i2c);
            break;

        case I2C_SLAVE_FINISH:
            break;

        default:
            break;
    }

}

/**
 * @brief Helper function to initilize I2C slave on the Pi Pico.
 * 
 * @param[in] i2c The I2C hardware controller bus
 * @param[in] address The slave address to set the Pi Pico
 * @param[in] baudrate The baudrate at which I2C will communicate 
 * @param[in] sda_pin The GPIO pin number on the Pi Pico for the I2C data line
 * @param[in] scl_pin The GPIO pin number on the Pi Pico for the I2C clock line
 */
void auto_init_i2c_slave(
    i2c_inst_t* i2c,
    uint8_t address,
    uint baudrate,
    uint sda_pin,
    uint scl_pin
) {
    gpio_init(sda_pin);
    gpio_init(scl_pin);

    // USE EXTERNAL RESISTORS FOR I2C
    gpio_set_function(sda_pin, GPIO_FUNC_I2C);
    gpio_set_function(scl_pin, GPIO_FUNC_I2C);

    i2c_init(i2c, baudrate);

    // Set pi pico to slave
    i2c_slave_init(i2c, address, &i2c_slave_handler);

}