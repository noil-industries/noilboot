OUT ?= ../build/noilboot
EFI_INCLUDE ?= /usr/include/efi
EFI_LIB ?= /usr/lib
EFI_FLAGS = -std=c99 -Os -Wall -Wextra -Werror -fpic -ffreestanding \
	-fno-stack-protector -fshort-wchar -mno-red-zone -DGNU_EFI_USE_MS_ABI

$(OUT)/noilboot.efi: $(OUT)/noilboot.so
	objcopy -j .text -j .sdata -j .data -j .dynamic -j .dynsym -j .rel \
		-j .rela -j .reloc --target=efi-app-x86_64 $< $@

$(OUT)/noilboot.so: $(OUT)/noilboot.o
	$(LD) -nostdlib -znocombreloc -T $(EFI_LIB)/elf_x86_64_efi.lds \
		-shared -Bsymbolic $(EFI_LIB)/crt0-efi-x86_64.o $< \
		-L$(EFI_LIB) -lefi -lgnuefi -o $@

$(OUT)/noilboot.o: noilboot.c Makefile
	mkdir -p $(OUT)
	$(CC) $(EFI_FLAGS) -I$(EFI_INCLUDE) -I$(EFI_INCLUDE)/x86_64 -c $< -o $@
