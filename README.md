# Lightweight Printf Implementation

A portable, lightweight printf implementation designed for embedded systems and bare-metal environments.

## Features

- **Complete printf family**: `printf()`, `sprintf()`, `snprintf()`
- **Standard I/O functions**: `puts()`, `fputs()`, `putc()`, `putchar()`, `fputc()`
- **Comprehensive format support**:
  - Integer types: `char`, `short`, `int`, `long`, `long long` (signed/unsigned)
  - Floating point: `float`, `double` (optional)
  - Format specifiers: `%c`, `%s`, `%d`, `%i`, `%u`, `%x`, `%X`, `%o`, `%p`
  - Length modifiers: `hh`, `h`, `l`, `ll`, `z`, `t`
  - Width and precision specifiers
  - Flags: `-`, `+`, `0`, space, `#`

## Configuration Options

### Floating Point Support
```c
// Disable floating point to reduce code size
#define PRINTF_DISABLE_FLOAT
```

### Division Optimization
```c
// Use hardware division instead of optimized bit operations
#define PRINTF_USE_HARDWARE_DIV
```

## File Structure

- **[printf.c](printf.c)** - Core printf implementation with format parsing
- **[puts.c](puts.c)** - String output functions (`puts`, `fputs`)
- **[putc.c](putc.c)** - Character output functions (`putc`, `putchar`, `fputc`)
- **[write.c](write.c)** - System call interface (platform-specific)
- **[example.c](example.c)** - Comprehensive test and demonstration program
- **[Makefile](Makefile)** - Build system with multiple targets

## Quick Start

### Build and Run Example
```bash
make
make run
```

### Build for POSIX/Native Testing
```bash
make posix
make run
```

### Build Static Library
```bash
make library
```

### Cross-Compile for RISC-V
```bash
make riscv
```

### Debug Build
```bash
make debug
```

## Platform Integration

The library uses a single `_write()` function for all output operations. Implement this function for your target platform:

### POSIX/Linux/macOS
```c
#include <unistd.h>
int _write(int file, const void *ptr, size_t len) {
    return write(file, ptr, len);
}
```

### RISC-V with UART Output
```c
// Example for RISC-V with memory-mapped UART
#define UART_BASE    0x10000000
#define UART_TXDATA  (*(volatile uint32_t*)(UART_BASE + 0x00))
#define UART_TXFULL  (1U << 31)

int _write(int file, const void *ptr, size_t len) {
    const uint8_t *data = (const uint8_t*)ptr;
    for (size_t i = 0; i < len; i++) {
        while (UART_TXDATA & UART_TXFULL); // Wait for TX ready
        UART_TXDATA = data[i];
    }
    return len;
}
```

### STM32 HAL UART
```c
extern UART_HandleTypeDef huart2;

int _write(int file, const void *ptr, size_t len) {
    HAL_StatusTypeDef status = HAL_UART_Transmit(&huart2, (uint8_t*)ptr, len, 1000);
    return (status == HAL_OK) ? (int)len : -1;
}
```

### Custom Bare Metal UART
```c
int _write(int file, const void *ptr, size_t len) {
    const uint8_t *data = (const uint8_t*)ptr;
    for (size_t i = 0; i < len; i++) {
        // Wait for UART ready
        while (!(UART_STATUS & UART_TX_READY));
        UART_DATA = data[i];
    }
    return len;
}
```

## Usage Examples

### Basic Formatting
```c
printf("Hello %s!\n", "World");
printf("Number: %d, Hex: 0x%x\n", 42, 42);
printf("Float: %.2f\n", 3.14159);
```

### Width and Alignment
```c
printf("Right-aligned: %10s\n", "text");
printf("Left-aligned:  %-10s\n", "text");
printf("Zero-padded:   %05d\n", 42);
```

### Different Integer Types
```c
printf("char: %hhd\n", (char)127);
printf("short: %hd\n", (short)32767);
printf("long: %ld\n", 123456789L);
printf("long long: %lld\n", 123456789012345LL);
```

### Memory Management
```c
char buffer[100];
int len = snprintf(buffer, sizeof(buffer), "Formatted: %d", 123);
printf("Buffer contains: %s (length: %d)\n", buffer, len);
```

## Build Targets

| Target | Description |
|--------|-------------|
| `all` | Build example program (default) |
| `library` | Build static library (`libprintf.a`) |
| `clean` | Remove all build artifacts |
| `run` | Build and run example program |
| `debug` | Build with debug symbols and `-O0` |
| `size` | Build optimized for size (`-Os`) |
| `posix` | Build for POSIX/native platform |
| `riscv` | Cross-compile for RISC-V RV32I |
| `install` | Install library system-wide |
| `help` | Show available targets |

## Memory Usage

### Code Size (RISC-V RV32I, -Os optimization):
- **Core printf with float**: 4,551 bytes text + 80 bytes BSS
- **Core printf without float**: 3,375 bytes text + 80 bytes BSS (saves 1,176 bytes)
- **puts/fputs functions**: 182 bytes text
- **putc/putchar/fputc functions**: 152 bytes text
- **_write implementation**: 8 bytes text (stub)
- **Total library**: ~4.9KB with float, ~3.7KB without float

### RAM Usage:
- Stack buffer for number conversion: 64 bytes
- No heap allocation
- No static buffers (except optional write buffering)

## Compiler Compatibility

- **GCC** (4.8+)
- **Clang** (3.5+)  
- **RISC-V GCC** (xPack toolchain)
- **MSVC** (2015+)
- **IAR** (7.0+)
- **Keil MDK-ARM**

## Standards Compliance

- **C99** standard compliance
- **POSIX** compatible I/O semantics
- Thread-safe (no global state except platform `_write()`)
- Reentrant (safe for interrupt contexts)

## Performance

### Optimizations:
- Division-free number conversion (default)
- Minimal stack usage
- No dynamic memory allocation
- Optimized format string parsing
- Optional write buffering

### Benchmarks (RISC-V RV32I with xPack GCC 15.2.0):

**Code Size Breakdown:**
| Component | Size (bytes) | Description |
|-----------|-------------|-------------|
| printf.c (with float) | 4,551 + 80 BSS | Core formatting engine |
| printf.c (no float) | 3,375 + 80 BSS | Float support disabled |
| puts.c | 182 | String output functions |
| putc.c | 152 | Character output functions |
| write.c | 8 | Platform interface stub |

**Optimization Impact:**
| Configuration | Text Size | BSS | Savings vs Default |
|---------------|-----------|-----|------------------|
| **With Float Support** | | | |
| Default (optimized div) | 4,551 | 80 | baseline |
| Hardware division | 4,319 | 80 | **232 bytes saved** |
| **Without Float Support** | | | |
| Default (optimized div) | 3,375 | 80 | baseline |
| Hardware division | 3,071 | 80 | **304 bytes saved** |

**Configuration Recommendations:**
- **Floating Point Impact**: Disabling float saves **1,176-1,248 bytes** (25-29% reduction)
- **Division Optimization**: Using hardware division saves **232-304 bytes** (5-9% reduction)  
- **Minimal Size**: Use `-DPRINTF_DISABLE_FLOAT -DPRINTF_USE_HARDWARE_DIV` for smallest footprint

## License

This implementation is provided as-is for educational and commercial use. See individual source files for specific licensing terms.

## Contributing

1. Fork the repository
2. Create a feature branch
3. Add tests for new functionality
4. Ensure all tests pass
5. Submit a pull request

## Support

For platform-specific integration help or bug reports, please create an issue with:
- Target platform/microcontroller
- Compiler and version
- Build configuration
- Error messages or unexpected behavior

---

*This printf implementation prioritizes small code size, portability, and reliability for embedded systems while maintaining compatibility with standard C library semantics.*
