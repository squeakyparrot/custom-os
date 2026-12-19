# If in doubt, see the cookbook
# https://makefiletutorial.com/#getting-started
# All the riscv specific gcc flags are here
# https://gcc.gnu.org/onlinedocs/gcc/RISC-V-Options.html

# Hardware
QEMU = qemu-system-riscv64

# Toolchain
TOOLPREFIX = riscv64-unknown-elf-
CC = $(TOOLPREFIX)gcc
LD = $(TOOLPREFIX)ld
OBJCOPY = $(TOOLPREFIX)objcopy
OBJDUMP = $(TOOLPREFIX)objdump

# Codebase structure
BUILD_DIR := build
SRC_DIRS 	:= arch drivers kernel platform
LDSCRIPT 	:= platform/qemu-virt/linker.ld
EXEC 			:= kernel.elf
DMP 			:= kernel.dmp

# Source directories
SRCS := $(shell find $(SRC_DIRS) -name "*.c" -or -name "*.S")

# Object files name converted from the list of sources names
# e.g. kernel/main.c -> build/kernel/main.c.o
OBJS := $(SRCS:%=$(BUILD_DIR)/%.o)

# FLAGS ///////////////////////////////////////////////////////

# Architecture
ARCHFLAGS := -march=rv64imac_zicsr # rv64 with the csr extension
ARCHFLAGS += -mabi=lp64
ARCHFLAGS += -mcmodel=medany # code & data must reside within +-2GB anywehre in memory, allows use of auipc etc
ARCHFLAGS += -mno-relax # do linker relaxation

# Preprocessor
CPPFLAGS := -I. # search headers from project root
CPPFLAGS += -MMD # generate dependency .d files
CPPFLAGS += -MP 

# C compiler
CFLAGS := $(ARCHFLAGS)
CFLAGS += -Wall -Wextra -Werror
CFLAGS += -std=gnu11
CFLAGS += -Og -g -fno-omit-frame-pointer
CFLAGS += -ffreestanding
CFLAGS += -fno-stack-protector
CFLAGS += -fno-pie

# Assembly
ASFLAGS := $(ARCHFLAGS)
ASFLAGS += -g # debugging info

# Linker
LDFLAGS := -T $(LDSCRIPT) # custom linkerscript.
LDFLAGS += --no-relax

# Running in QEMU
QEMUFLAGS := -machine virt # use the generic virt board
QEMUFLAGS += -m 128M # Amount of RAM
QEMUFLAGS += -smp 1 # Number of Logical CPUs (harts)
QEMUFLAGS += -nographic # use terminal, no graphics display
QEMUFLAGS += -bios none # Don't load default opensbi firmware
QEMUFLAGS += -kernel $(BUILD_DIR)/$(EXEC)

# Objdump
DUMPFLAGS := -d # disassemble

# TARGETS ///////////////////////////////////////////////////////

# To make build/kernel.elf we need all the compiled .o files
# Note: the ld script itself should be a prereq because LDFLAGS depend on it
$(BUILD_DIR)/$(EXEC): $(OBJS) $(LDSCRIPT)
	$(LD) $(LDFLAGS) $(OBJS) -o $(EXEC)

# To make the .o files from source we need the .c file.
$(BUILD_DIR)/%.c.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# To make the .o files from assembly we need the .S file.
$(BUILD_DIR)/%.S.o: %.S
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(ASFLAGS) -c $< -o $@

# ACTIONS ///////////////////////////////////////////////////////

.PHONY: clean dump run

run: $(EXEC)
	$(QEMU) $(QEMUFLAGS)

dump: $(EXEC)
	$(OBJDUMP) $(DUMPFLAGS) $(EXEC) > $(BUILD_DIR)/$(DMP)

clean:
	rm -rf -- "$(BUILD_DIR)"

# Allow missing dependencies during the first build
-include $(OBJS:.o=.d)