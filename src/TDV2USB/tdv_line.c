//
// The serial line to the keyboard.
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Ronny Hansen
// RetroCore Labs - TDV2USB, Tandberg TDV 2200 S keyboard to USB adapter
//

#include "tdv_line.h"

#include "driver/uart.h"
#include "freertos/FreeRTOS.h"
#include "sdkconfig.h"

// Same two module pads on both boards: J2.6 to the line chip's DI, J2.5 from its RO.
#if defined(CONFIG_IDF_TARGET_ESP32S2)
#define PIN_TO_KEYBOARD 11
#define PIN_FROM_KEYBOARD 9
#elif defined(CONFIG_IDF_TARGET_ESP32S3)
#define PIN_TO_KEYBOARD 11
#define PIN_FROM_KEYBOARD 13
#else
#error "TDV2USB needs an ESP32-S2 or an ESP32-S3"
#endif

// The two directions run at different speeds, so each has its own serial unit. The S2 has only
// these two. Unit 0 receives: chip start-up and crash texts go out on unit 0's own pin, and so
// never reach the keyboard.
#define UNIT_RECEIVE UART_NUM_0
#define UNIT_SEND UART_NUM_1
#define BAUD_RECEIVE 2400
#define BAUD_SEND 600
#define BUFFER_BYTES 256

static int open_unit(uart_port_t unit, int baud, uart_stop_bits_t stop_bits, int tx_pin, int rx_pin)
{
    const uart_config_t config = {
        .baud_rate = baud,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = stop_bits,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    if (uart_driver_install(unit, BUFFER_BYTES, BUFFER_BYTES, 0, NULL, 0) != ESP_OK)
    {
        return -1;
    }
    if (uart_param_config(unit, &config) != ESP_OK)
    {
        return -1;
    }
    if (uart_set_pin(unit, tx_pin, rx_pin, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE) != ESP_OK)
    {
        return -1;
    }
    return 0;
}

int tdv_line_open(void)
{
    if (open_unit(UNIT_RECEIVE, BAUD_RECEIVE, UART_STOP_BITS_1, UART_PIN_NO_CHANGE,
                  PIN_FROM_KEYBOARD) != 0)
    {
        return -1;
    }
    // Two stop bits, as the terminal sends.
    return open_unit(UNIT_SEND, BAUD_SEND, UART_STOP_BITS_2, PIN_TO_KEYBOARD, UART_PIN_NO_CHANGE);
}

int tdv_line_read(uint8_t *buffer, size_t size, uint32_t wait_ms)
{
    size_t waiting = 0;

    if ((buffer == NULL) || (size == 0))
    {
        return -1;
    }
    if (uart_get_buffered_data_len(UNIT_RECEIVE, &waiting) != ESP_OK)
    {
        return -1;
    }
    // Ask for what is already there, or wait for one byte: asking for more would hold a key back
    // until the wait ran out.
    if (waiting == 0)
    {
        waiting = 1;
    }
    if (waiting > size)
    {
        waiting = size;
    }
    return uart_read_bytes(UNIT_RECEIVE, buffer, (uint32_t)waiting, pdMS_TO_TICKS(wait_ms));
}

int tdv_line_send(uint8_t command)
{
    return (uart_write_bytes(UNIT_SEND, &command, 1) == 1) ? 0 : -1;
}
