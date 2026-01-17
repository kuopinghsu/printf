/*
 * _write() system call reference implementation
 * 
 * This is a reference implementation for various platforms.
 * In a real embedded system, this would interface with:
 * - UART hardware
 * - USB CDC
 * - SWO debug output
 * - Custom communication interface
 */

#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * POSIX/Unix implementation (for testing on development machine)
 * Uses standard write() system call
 */
#if defined(__unix__) || defined(__APPLE__) || defined(__linux__)

int _write(int file, const void *ptr, size_t len) {
    // Use standard POSIX write for stdout/stderr
    return write(file, ptr, len);
}

/*
 * ARM Cortex-M with SWO debug output
 * Outputs to SWO trace port for debugging
 */
#elif defined(__ARM_ARCH) && defined(DEBUG_SWO)

#define ITM_STIM0   (*(volatile uint32_t*)0xE0000000)
#define ITM_TER     (*(volatile uint32_t*)0xE0000E00)
#define ITM_TCR     (*(volatile uint32_t*)0xE0000E80)

int _write(int file, const void *ptr, size_t len) {
    (void)file; // Ignore file descriptor
    
    // Check if SWO is enabled
    if (!(ITM_TCR & 1) || !(ITM_TER & 1)) {
        return len; // Pretend success if SWO not available
    }
    
    const uint8_t *data = (const uint8_t*)ptr;
    for (size_t i = 0; i < len; i++) {
        // Wait for stimulus port to be ready
        while (!(ITM_STIM0 & 1));
        ITM_STIM0 = data[i];
    }
    
    return len;
}

/*
 * STM32 UART implementation example
 * Replace UART2 with your specific UART peripheral
 */
#elif defined(STM32) && defined(USE_UART)

// STM32-specific includes would go here
// #include "stm32f4xx_hal.h"

extern UART_HandleTypeDef huart2; // Defined in your main.c or uart.c

int _write(int file, const void *ptr, size_t len) {
    (void)file; // Ignore file descriptor
    
    // Use HAL UART transmit function
    HAL_StatusTypeDef status = HAL_UART_Transmit(&huart2, (uint8_t*)ptr, len, 1000);
    
    return (status == HAL_OK) ? (int)len : -1;
}

/*
 * ESP32/ESP-IDF implementation
 */
#elif defined(ESP32)

#include "esp_log.h"

int _write(int file, const void *ptr, size_t len) {
    (void)file; // Ignore file descriptor
    
    // Use ESP-IDF logging output
    const char *data = (const char*)ptr;
    for (size_t i = 0; i < len; i++) {
        putchar(data[i]);
    }
    
    return len;
}

/*
 * Arduino implementation
 */
#elif defined(ARDUINO)

extern "C" {
#include <Arduino.h>

int _write(int file, const void *ptr, size_t len) {
    (void)file; // Ignore file descriptor
    
    const uint8_t *data = (const uint8_t*)ptr;
    size_t written = Serial.write(data, len);
    
    return written;
}

}

/*
 * Bare metal implementation stub
 * Replace this with your hardware-specific output
 */
#else

// Example for a custom UART implementation
static void uart_send_byte(uint8_t byte) {
    // Wait for transmit buffer to be empty
    // while (!(UART_STATUS & UART_TX_EMPTY));
    
    // Send byte
    // UART_DATA = byte;
    
    // For this stub, do nothing
    (void)byte;
}

int _write(int file, const void *ptr, size_t len) {
    (void)file; // Ignore file descriptor in bare metal
    
    const uint8_t *data = (const uint8_t*)ptr;
    
    for (size_t i = 0; i < len; i++) {
        uart_send_byte(data[i]);
        
        // Optional: Convert LF to CRLF for terminal compatibility
        if (data[i] == '\n') {
            uart_send_byte('\r');
        }
    }
    
    return len; // Return number of bytes written
}

#endif

/*
 * Alternative implementations for different file descriptors
 * Uncomment and modify as needed
 */

/*
// Multi-output implementation
int _write(int file, const void *ptr, size_t len) {
    switch (file) {
        case 1: // stdout
        case 2: // stderr
            // Send to primary output (UART, USB CDC, etc.)
            return uart_write(ptr, len);
            
        case 3: // Custom file descriptor for logging
            // Send to secondary output (SD card, network, etc.)
            return log_write(ptr, len);
            
        default:
            return -1; // Unsupported file descriptor
    }
}
*/

/*
// Buffered implementation for better performance
#define WRITE_BUFFER_SIZE 128
static uint8_t write_buffer[WRITE_BUFFER_SIZE];
static size_t buffer_pos = 0;

static void flush_buffer(void) {
    if (buffer_pos > 0) {
        uart_transmit(write_buffer, buffer_pos);
        buffer_pos = 0;
    }
}

int _write(int file, const void *ptr, size_t len) {
    (void)file;
    
    const uint8_t *data = (const uint8_t*)ptr;
    
    for (size_t i = 0; i < len; i++) {
        write_buffer[buffer_pos++] = data[i];
        
        // Flush on newline or buffer full
        if (data[i] == '\n' || buffer_pos >= WRITE_BUFFER_SIZE) {
            flush_buffer();
        }
    }
    
    return len;
}
*/

#ifdef __cplusplus
}
#endif