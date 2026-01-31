# Toolchain setup 
CC = arm-none-eabi-gcc
AS = arm-none-eabi-as
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

# Flags pentru Cortex-M4 
CFLAGS  = -mcpu=cortex-m4 -mthumb -g -O0 -Wall -ffunction-sections -fdata-sections
CFLAGS += -I. -Ikernel/include -Ihal/include
CFLAGS += -DSTM32F4

# Assembly flags
ASFLAGS = -mcpu=cortex-m4 -mthumb -g

# Linker flags
LDFLAGS = -T linker.ld -nostartfiles -Wl,-Map=rtos.map
LDFLAGS += -Wl,--gc-sections -Wl,--print-memory-usage

# Fisiere sursa
SRCS_C = hal/startup.c \
         hal/cpu_port.c \
         hal/drivers.c \
         hal/drivers_uart.c \
         hal/semihosting.c \
         kernel/scheduler.c \
         kernel/tasks.c \
         kernel/time.c \
         kernel/sync.c \
         app/main.c

SRCS_S = hal/context_switch.s

# Generare obiecte
OBJS = $(SRCS_C:.c=.o) $(SRCS_S:.s=.o)

# Numele executabilului final
TARGET = rtos

# Regula implicita (Build All)
all: $(TARGET).elf
	@echo "=========================================="
	@echo "Build successful!"
	@echo "=========================================="
	$(SIZE) $(TARGET).elf

# Linkare
$(TARGET).elf: $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $@
	$(OBJCOPY) -O binary $@ $(TARGET).bin
	@echo "Created $(TARGET).elf and $(TARGET).bin"

# Compilare C
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compilare Assembly
%.o: %.s
	$(AS) $(ASFLAGS) -c $< -o $@

# Curatare
clean:
	@echo "Cleaning..."
	@if exist $(OBJS) del /Q $(OBJS) 2>nul
	@if exist $(TARGET).elf del /Q $(TARGET).elf 2>nul
	@if exist $(TARGET).bin del /Q $(TARGET).bin 2>nul
	@if exist $(TARGET).map del /Q $(TARGET).map 2>nul
	@echo "Clean complete"

# Rebuild
rebuild: clean all

.PHONY: all clean rebuild
