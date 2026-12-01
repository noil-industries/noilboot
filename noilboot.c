#include <efi.h>
#include <efilib.h>

EFI_STATUS efi_main(EFI_HANDLE image, EFI_SYSTEM_TABLE *system)
{
	EFI_BOOT_SERVICES *boot = system->BootServices;
	EFI_LOADED_IMAGE *self, *kernel;
	EFI_DEVICE_PATH *path;
	EFI_HANDLE kernel_image = NULL;
	EFI_STATUS status;

	InitializeLib(image, system);
	status = boot->HandleProtocol(image, &LoadedImageProtocol, (void **)&self);
	if (EFI_ERROR(status))
		goto failed;

	path = FileDevicePath(self->DeviceHandle, L"\\EFI\\BOOT\\NOIL.EFI");
	if (!path) {
		status = EFI_OUT_OF_RESOURCES;
		goto failed;
	}
	status = boot->LoadImage(FALSE, image, path, NULL, 0, &kernel_image);
	boot->FreePool(path);
	if (EFI_ERROR(status))
		goto unload;

	if (self->LoadOptionsSize) {
		status = boot->HandleProtocol(kernel_image, &LoadedImageProtocol, (void **)&kernel);
		if (EFI_ERROR(status))
			goto unload;
		kernel->LoadOptions = self->LoadOptions;
		kernel->LoadOptionsSize = self->LoadOptionsSize;
	}
	status = boot->StartImage(kernel_image, NULL, NULL);
	if (!EFI_ERROR(status))
		return status;
	goto failed;

unload:
	if (kernel_image)
		boot->UnloadImage(kernel_image);
failed:
	Print(L"noilboot: could not boot \\EFI\\BOOT\\NOIL.EFI (%r)\r\n", status);
	return status;
}
