# Compiler and Tools definitions
CC = gcc
AS = nasm
LD = ld

# Target flags to build a raw, standalone 32-bit protected-mode binary
CPPFLAGS = -I. -Iboot -Ikernel -Idrivers -Idrivers/clock -Idrivers/input \
	-Idrivers/storage -Idrivers/video -Ihardware -Iyip_shell
CFLAGS = -m32 -ffreestanding -fno-stack-protector -nostartfiles -nodefaultlibs \
	-Wall -Wextra -MMD -MP -c
ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -z noexecstack -T linker.ld

# Output targets
KERNEL = silverfox.bin
ISO_IMAGE = silverfox.iso
ISO_DIR = iso
BUILD_DIR = build
GRUB_CFG = $(ISO_DIR)/boot/grub/grub.cfg
USB_DEVICE ?= /dev/sda
DISK_IMAGE = Silverfox-disk.img

C_SOURCES = $(shell find kernel drivers hardware yip_shell -name '*.c' -print)
C_OBJECTS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SOURCES))
BOOT_OBJECT = $(BUILD_DIR)/boot/boot.o
DEPENDENCIES = $(C_OBJECTS:.o=.d) $(BOOT_OBJECT:.o=.d)

.PHONY: all usb USB clean run run_with_disk disk reset_disk lines

# Build pipeline
all: $(ISO_IMAGE)

$(BOOT_OBJECT): boot/boot.asm
	mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

$(BUILD_DIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -o $@

$(KERNEL): $(BOOT_OBJECT) $(C_OBJECTS)
	$(LD) $(LDFLAGS) $^ -o $@

$(ISO_IMAGE): $(KERNEL)
	mkdir -p iso/boot/grub/i386-pc
	cp $(KERNEL) iso/boot/os.bin
	
	# Create GRUB configuration
	printf '%s\n' \
		'set timeout=0' \
		'set default=0' \
		'menuentry "silverfox" {' \
		'    multiboot /boot/os.bin' \
		'    boot' \
		'}' > $(GRUB_CFG)

	# Generate lean core image with grub-mkimage
	grub-mkimage -O i386-pc -o iso/boot/grub/i386-pc/core.img \
		-p /boot/grub biosdisk multiboot normal part_msdos iso9660

	# Generate eltorito.img
	cat /usr/lib/grub/i386-pc/cdboot.img iso/boot/grub/i386-pc/core.img > \
	iso/boot/grub/i386-pc/eltorito.img

	# Build ISO using xorriso directly
	xorriso -as mkisofs \
		--grub2-mbr /usr/lib/grub/i386-pc/boot_hybrid.img \
		-b boot/grub/i386-pc/eltorito.img \
		-no-emul-boot -boot-load-size 4 -boot-info-table \
		--grub2-boot-info \
		--protective-msdos-label \
		-o $@ $(ISO_DIR)

usb: silverfox.iso
	@test -b "$(USB_DEVICE)" || { \
		echo "Error: $(USB_DEVICE) is not a block device; set USB_DEVICE to the whole USB disk." >&2; \
		exit 1; \
	}
	@echo "Writing $(ISO_IMAGE) to $(USB_DEVICE)"
	sudo dd if=$(ISO_IMAGE) of=$(USB_DEVICE) bs=4M status=progress conv=fdatasync

USB: silverfox.bin
	@test -b "$(USB_DEVICE)" || { \
		echo "Error: $(USB_DEVICE) is not a block device; set USB_DEVICE to the whole USB disk." >&2; \
		exit 1; \
	}
	@echo "Writing $(KERNEL) to $(USB_DEVICE)"
	sudo dd if=$(KERNEL) of=$(USB_DEVICE) bs=4M status=progress conv=fdatasync

clean:
	rm -rf $(BUILD_DIR) iso
	rm -f $(KERNEL) $(ISO_IMAGE)

lines:
	find boot kernel drivers hardware yip_shell -type f \
		\( -name '*.c' -o -name '*.h' -o -name '*.asm' \) \
		-print0 | xargs -0r wc -l

run: silverfox.iso
	qemu-system-i386 -cdrom $(ISO_IMAGE)

run_with_disk: silverfox.iso $(DISK_IMAGE)
	qemu-system-i386 -cdrom $(ISO_IMAGE) \
		-drive file=$(DISK_IMAGE),format=raw,if=ide,index=0

$(DISK_IMAGE):
	qemu-img create -f raw $@ 64M

disk: $(DISK_IMAGE)

reset_disk:
	@printf 'This will erase %s. Type RESET to continue: ' "$(DISK_IMAGE)"; \
	read -r answer; \
	[ "$$answer" = "RESET" ] || { echo "Disk reset cancelled."; exit 1; }; \
	rm -f -- "$(DISK_IMAGE)" && qemu-img create -f raw "$(DISK_IMAGE)" 64M

-include $(DEPENDENCIES)