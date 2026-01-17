# Makefile for Printf Library
# Cross-platform build system for embedded printf implementation

# Compiler settings
CC = gcc
AR = ar
CFLAGS = -Wall -Wextra -std=c99 -Os
LDFLAGS = 

# Optional features (uncomment to disable/enable)
# CFLAGS += -DPRINTF_DISABLE_FLOAT     # Disable floating point support
# CFLAGS += -DPRINTF_USE_HARDWARE_DIV  # Use hardware division instead of optimized

# Target executable
TARGET = example
LIBRARY = libprintf.a

# Source files
SOURCES = printf.c puts.c putc.c write.c
EXAMPLE_SRC = example.c

# Object files
OBJECTS = $(SOURCES:.c=.o)
EXAMPLE_OBJ = $(EXAMPLE_SRC:.c=.o)

# Default target
all: $(TARGET)

# Build the example program
$(TARGET): $(OBJECTS) $(EXAMPLE_OBJ)
	$(CC) $(OBJECTS) $(EXAMPLE_OBJ) -o $(TARGET) $(LDFLAGS)

# Build static library
library: $(LIBRARY)

$(LIBRARY): $(OBJECTS)
	$(AR) rcs $(LIBRARY) $(OBJECTS)

# Compile source files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(EXAMPLE_OBJ) $(TARGET) $(LIBRARY)

# Install library (optional)
install: $(LIBRARY)
	mkdir -p /usr/local/lib
	mkdir -p /usr/local/include
	cp $(LIBRARY) /usr/local/lib/
	cp *.h /usr/local/include/ 2>/dev/null || true

# Run the example
run: $(TARGET)
	./$(TARGET)

# Debug build
debug: CFLAGS += -g -DDEBUG -O0
debug: $(TARGET)

# Optimized build for size
size: CFLAGS += -Os -DNDEBUG
size: $(TARGET)

# POSIX/Native build for testing
posix: CC = gcc
posix: CFLAGS += -DPOSIX_BUILD
posix: $(TARGET)

# Cross-compilation for RISC-V RV32I
riscv: CC = riscv-none-elf-gcc
riscv: AR = riscv-none-elf-ar
riscv: CFLAGS += -march=rv32i -mabi=ilp32
riscv: LDFLAGS += --specs=nosys.specs
riscv: $(LIBRARY)

# Show help
help:
	@echo "Available targets:"
	@echo "  all      - Build example program (default)"
	@echo "  library  - Build static library"
	@echo "  clean    - Remove build artifacts"
	@echo "  run      - Build and run example"
	@echo "  debug    - Build with debug symbols"
	@echo "  size     - Build optimized for size"
	@echo "  posix    - Build for POSIX/native platform"
	@echo "  riscv    - Cross-compile for RISC-V RV32I"
	@echo "  install  - Install library system-wide"
	@echo "  help     - Show this help"

.PHONY: all library clean install run debug size posix riscv help
