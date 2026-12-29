# If in doubt, see the cookbook
# https://makefiletutorial.com/#getting-started
# All the riscv specific gcc flags are here
# https://gcc.gnu.org/onlinedocs/gcc/RISC-V-Options.html

# Set default target
.DEFAULT_GOAL := all

# Hardware
QEMU := qemu-system-riscv64

# Toolchain
TOOLPREFIX := riscv64-unknown-elf-
CC := $(TOOLPREFIX)gcc
LD := $(TOOLPREFIX)ld
OBJCOPY := $(TOOLPREFIX)objcopy
OBJDUMP := $(TOOLPREFIX)objdump

# Codebase structure
BUILD_DIR := build
SRC_DIRS 	:= app arch drivers kernel platform
# Directory for QEMU logs
LOGS_DIR  := logs
LOGFILE   := kernel.log
LDSCRIPT 	:= platform/qemu-virt/linker.ld
EXEC 			:= kernel.elf
DMP 			:= kernel.dmp

# Source directories
SRCS := $(shell find $(SRC_DIRS) -name "*.c" -or -name "*.S")

# Object files name converted from the list of sources names
# e.g. kernel/main.c -> build/kernel/main.c.o
OBJS := $(SRCS:%=$(BUILD_DIR)/%.o)

# Python test drivers sources
PYTHON := uv run
UNITTEST_RUNNER := tests/runner/unit.py

# FLAGS ///////////////////////////////////////////////////////

# Architecture see https://gcc.gnu.org/onlinedocs/gcc/RISC-V-Options.html
ARCHFLAGS := -march=rv64imac_zicsr # rv64 with the csr extension
ARCHFLAGS += -mabi=lp64
ARCHFLAGS += -mcmodel=medany # code & data must reside within +-2GB anywhere 
                             # in memory, allows use of auipc etc
ARCHFLAGS += -mno-relax # take advantage of linker relaxation

# Preprocessor
CPPFLAGS := -I. # search headers from project root
CPPFLAGS += -MMD # generate dependency .d files
CPPFLAGS += -MP 

# C compiler
CFLAGS := $(ARCHFLAGS)
CFLAGS += -Wall -Wextra -Werror
CFLAGS += -std=gnu17 # use C17 with gnu extensions 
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

# Linker libraries e.g. libgcc.a
LDLIBS := $(shell $(CC) $(ARCHFLAGS) -print-libgcc-file-name)

# Running in QEMU
QEMUFLAGS := -machine virt # use the generic virt board
QEMUFLAGS += -m 128M # Amount of RAM
QEMUFLAGS += -smp 1 # Number of Logical CPUs (harts)
QEMUFLAGS += -nographic # use terminal, no graphics display
QEMUFLAGS += -bios none # Don't load default opensbi firmware
QEMUFLAGS += -d int -D $(LOGS_DIR)/$(LOGFILE) # show interrupt logs in tracing.
                    # For all possible traces see qemu-system-riscv64 -d help
QEMUFLAGS += -kernel $(BUILD_DIR)/$(EXEC)

# Objdump
DUMPFLAGS := -d # disassemble

# TARGETS ///////////////////////////////////////////////////////

# Dependency chain:
# kernel.dmp -> kernel.elf -> foo.c.o/bar.S.o -> foo.c/bar.s
.PHONY: all
all: $(BUILD_DIR)/$(DMP)

# To make the dump file
$(BUILD_DIR)/$(DMP): $(BUILD_DIR)/$(EXEC)
	$(OBJDUMP) $(DUMPFLAGS) $(BUILD_DIR)/$(EXEC) > $(BUILD_DIR)/$(DMP)

# To make build/kernel.elf we need all the compiled .o files
# Note: the ld script itself should be a prereq because LDFLAGS depend on it
$(BUILD_DIR)/$(EXEC): $(OBJS) $(LDSCRIPT)
	$(LD) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $(BUILD_DIR)/$(EXEC)

# To make the .o files from source we need the .c file.
$(BUILD_DIR)/%.c.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# To make the .o files from assembly we need the .S file.
$(BUILD_DIR)/%.S.o: %.S
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(ASFLAGS) -c $< -o $@

# ACTIONS ///////////////////////////////////////////////////////

.PHONY: clean run test-unit

run: $(BUILD_DIR)/$(EXEC)
	mkdir -p $(LOGS_DIR)
	$(QEMU) $(QEMUFLAGS)

clean:
	rm -rf -- "$(BUILD_DIR)"

test-unit: 
	$(PYTHON) $(UNITTEST_RUNNER)

# Allow missing dependencies during the first build
-include $(OBJS:.o=.d)