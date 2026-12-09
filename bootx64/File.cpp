/**
 * @file Include/File.h
 * @author LinhengXilan
 * @version 0.0.0.4
 * @date 2026-12-9
 */

#include <File.h>
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/LoadedImage.h>
#include <Guid/FileInfo.h>
#include <Library/MemoryAllocationLib.h>

EFI_STATUS OpenBootVolume(EFI_HANDLE imageHandle, EFI_FILE_PROTOCOL** root)
{
	if (imageHandle == NULL || root == NULL)
	{
		return EFI_INVALID_PARAMETER;
	}
	*root = NULL;

	EFI_STATUS status = EFI_SUCCESS;

	EFI_LOADED_IMAGE_PROTOCOL* loadedImage = NULL;
	status = gBS->OpenProtocol(imageHandle, &gEfiLoadedImageProtocolGuid, reinterpret_cast<VOID**>(&loadedImage), imageHandle, NULL, EFI_OPEN_PROTOCOL_GET_PROTOCOL);
	if (EFI_ERROR(status))
	{
		return status;
	}
	if (loadedImage == NULL)
	{
		return EFI_NOT_FOUND;
	}

	EFI_SIMPLE_FILE_SYSTEM_PROTOCOL* fs = NULL;
	status = gBS->OpenProtocol(loadedImage->DeviceHandle, &gEfiSimpleFileSystemProtocolGuid, reinterpret_cast<VOID**>(&fs), imageHandle, NULL, EFI_OPEN_PROTOCOL_GET_PROTOCOL);
	if (EFI_ERROR(status))
	{
		return status;
	}


	return fs->OpenVolume(fs, root);
}

EFI_STATUS ReadFile(IN EFI_FILE_PROTOCOL* root, IN CONST CHAR16* path, OUT VOID** buffer, OUT UINTN* bufferSize)
{
	if (root == NULL || path == NULL || buffer == NULL || bufferSize == NULL)
	{
		return EFI_INVALID_PARAMETER;
	}
	*buffer = NULL;
	*bufferSize = 0;

	EFI_STATUS status = EFI_SUCCESS;

	EFI_FILE_PROTOCOL* file = NULL;
	status = root->Open(root, &file, const_cast<CHAR16*>(path), EFI_FILE_MODE_READ, 0);
	if (EFI_ERROR(status))
	{
		return status;
	}

	UINTN infoSize = sizeof(EFI_FILE_INFO);
	EFI_FILE_INFO* info = static_cast<EFI_FILE_INFO*>(AllocatePool(infoSize));
	if (info == NULL)
	{
		file->Close(file);
		return EFI_OUT_OF_RESOURCES;
	}
	status = file->GetInfo(file, &gEfiFileInfoGuid, &infoSize, info);
	if (status == EFI_BUFFER_TOO_SMALL)
	{
		FreePool(info);
		info = static_cast<EFI_FILE_INFO*>(AllocatePool(infoSize));
		if (info == NULL)
		{
			file->Close(file);
			return EFI_OUT_OF_RESOURCES;
		}
		status = file->GetInfo(file, &gEfiFileInfoGuid, &infoSize, info);
	}
	if (EFI_ERROR(status))
	{
		FreePool(info);
		file->Close(file);
		return status;
	}

	UINTN fileSize = info->FileSize;
	FreePool(info);
	if (fileSize == 0)
	{
		file->Close(file);
		return EFI_NOT_FOUND;
	}

	if (fileSize > 2u * 1024u)
	{
		file->Close(file);
		return EFI_LOAD_ERROR;
	}

	UINT8* fileData = static_cast<UINT8*>(AllocatePool(fileSize));
	if (fileData == NULL)
	{
		file->Close(file);
		return EFI_OUT_OF_RESOURCES;
	}
	UINTN totalSize = 0;
	while (totalSize < fileSize)
	{
		UINTN readSize = fileSize - totalSize;
		status = file->Read(file, &readSize, fileData + totalSize);
		if (EFI_ERROR(status) || readSize == 0)
		{
			FreePool(fileData);
			file->Close(file);
			return EFI_ERROR(status) ? status : EFI_LOAD_ERROR;
		}
		totalSize += readSize;
	}

	file->Close(file);
	*buffer = fileData;
	*bufferSize = totalSize;

	return EFI_SUCCESS;
}