/**
 * @file UefiMain.cpp
 * @author LinhengXilan
 * @version 0.0.0.3
 * @date 2026-12-7
 */

#include <Library/UefiApplicationEntryPoint.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Protocol/SimpleFileSystem.h>

namespace
{
	EFI_SIMPLE_FILE_SYSTEM_PROTOCOL* gSimpleFileSystemProtocol = nullptr;
}

EFI_STATUS EFIAPI UefiMain(EFI_HANDLE imageHandle, EFI_SYSTEM_TABLE* systemTable)
{
    EFI_STATUS status = EFI_SUCCESS;

	/* vvv 打开内核文件 vvv */
	UINTN noHandles = 0;
	EFI_HANDLE* handles = nullptr;
	status = gBS->LocateHandleBuffer(ByProtocol, &gEfiSimpleFileSystemProtocolGuid, nullptr, &noHandles, &handles);
	if (EFI_ERROR(status))
	{
		Print(L"gBS->LocateHandleBuffer Error: %d", status);
	}
	status = gBS->OpenProtocol(
		handles[0],
		&gEfiSimpleFileSystemProtocolGuid,
		reinterpret_cast<void**>(&gSimpleFileSystemProtocol),
		imageHandle,
		nullptr,
		EFI_OPEN_PROTOCOL_BY_HANDLE_PROTOCOL
	);
	if (EFI_ERROR(status))
	{
		Print(L"gBS->OpenProtocol Error: %d", status);
	}
	EFI_FILE_PROTOCOL* kernelFile = nullptr;


	EFI_FILE_PROTOCOL* root;
	status = gSimpleFileSystemProtocol->OpenVolume(gSimpleFileSystemProtocol, &root);
	if (EFI_ERROR(status))
	{
		Print(L"gSimpleFileSystemProtocol->OpenVolume Error: %d", status);
	}
	CHAR16 kernelPath[] = L"Canalotos\\closkrnl.exe";
	status = root->Open(root, &kernelFile, kernelPath, EFI_FILE_MODE_READ, EFI_OPEN_PROTOCOL_GET_PROTOCOL);
	if (EFI_ERROR(status))
	{
		Print(L"root->Open Error: %d", status);
	}
	/* ^^^ 打开内核文件 ^^^ */

	Print(L"Hello UEFI World!\n");

    while (true)
    {
        
    }
    return status;
}

VOID EFIAPI ProcessLibraryConstructorList(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE* SystemTable)
{
    EFI_STATUS Status = UefiBootServicesTableLibConstructor(ImageHandle, SystemTable);
    ASSERT_EFI_ERROR(Status);

    // Status = UefiRuntimeServicesTableLibConstructor(ImageHandle, SystemTable);
    // ASSERT_EFI_ERROR(Status);
}

EFI_STATUS EFIAPI ProcessModuleEntryPointList(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE* SystemTable)
{
    return UefiMain(ImageHandle, SystemTable);
}

VOID EFIAPI ProcessLibraryDestructorList(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE* SystemTable)
{

}