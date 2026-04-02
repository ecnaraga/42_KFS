NAME = kfs

GCC = ${HOME}/opt/cross/bin/i686-elf-gcc
AS = nasm -f elf32
LD = ${HOME}/opt/cross/bin/i686-elf-ld

CFLAGS = -lgcc -Wall -Wextra -Werror -march=i386
CFLAGS += -ffreestanding -fno-builtin -nostdlib -nodefaultlibs
CFLAGS += -fno-stack-protector

LDFLAGS = -T src/linker.ld -Map kfs.map -z noexecstack

DIR_SOURCES = src/
DIR_OBJECTS = objs/

C_SOURCES = main.c \
			die.c \
			cpu/gdt.c \
			cpu/idt.c \
			cpu/timer.c \
			instr/asm.c \
			lib/io/keyboard.c \
			lib/io/multi_screen_utils.c \
			lib/io/term.c \
			lib/io/printk.c \
			lib/io/serial.c \
			lib/num/ft_atoi_base_uintptr.c \
			lib/num/ft_atoi_uint16.c \
			lib/num/itoa.c \
			lib/num/uitoa.c \
			lib/string/strlen.c \
			lib/string/strcmp.c \
			lib/string/strcpy.c \
			lib/string/strcat.c \
			lib/string/strncpy.c \
			lib/string/strncat.c \
			lib/string/strncmp.c \
			lib/string/strstr.c \
			lib/string/strtok.c \
			lib/string/reverse.c \
			lib/string/strchr.c \
			lib/string/strrchr.c \
			lib/memory/memset.c \
			lib/test/isuppcase.c \
			lib/test/islowcase.c \
			shell/prompt.c \
			shell/shell.c \
			shell/cmd/available_stack.c \
			shell/cmd/print_kernel_stack.c \
			shell/cmd/reboot.c \
			shell/cmd/used_stack.c
C_SOURCES := $(addprefix $(DIR_SOURCES), $(C_SOURCES))

ASM_SOURCES = 	boot.s \
				cpu/idts.s
ASM_SOURCES := $(addprefix $(DIR_SOURCES), $(ASM_SOURCES))

C_OBJECTS = $(patsubst $(DIR_SOURCES)%.c,$(DIR_OBJECTS)%.o,$(C_SOURCES))
ASM_OBJECTS = $(patsubst $(DIR_SOURCES)%.s,$(DIR_OBJECTS)%.o,$(ASM_SOURCES))
OBJECTS = $(C_OBJECTS) $(ASM_OBJECTS)

ISO_DIR = iso
GRUB_DIR = $(ISO_DIR)/boot/grub

all: $(NAME)

prerequisite:
	bash cross-compiler.sh

iso: $(NAME)
	mkdir -p $(GRUB_DIR)
	cp $(NAME) $(ISO_DIR)/boot/$(NAME)
	cp src/boot/grub.cfg $(GRUB_DIR)/grub.cfg
	grub-mkrescue -o $(NAME).iso $(ISO_DIR) \
	  --modules="multiboot" \
	  --compress=xz

run:
	qemu-system-i386 -cdrom $(NAME).iso -boot d -serial file:$(NAME).log

$(NAME): $(OBJECTS)
	$(LD) $(LDFLAGS) -o $@ $^

$(DIR_OBJECTS)%.o: $(DIR_SOURCES)%.c
	@mkdir -p $(dir $@)
	$(GCC) -c $(CFLAGS) $< -o $@

$(DIR_OBJECTS)%.o: $(DIR_SOURCES)%.s
	@mkdir -p $(dir $@)
	$(AS) $< -o $@

clean:
	rm -rf $(DIR_OBJECTS)

fclean: clean
	rm -f $(NAME).elf
	rm -f $(NAME).log
	rm -f $(NAME).map

re: fclean
	make all

.PHONY: all clean run run-debug iso re fclean start prerequisite gdb