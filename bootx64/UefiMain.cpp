/**
 * @file UefiMain.cpp
 * @author LinhengXilan
 * @version 0.0.0.4
 * @date 2026-12-9
 */

#include <Library/UefiApplicationEntryPoint.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Protocol/SimpleFileSystem.h>
#include <File.h>

EFI_STATUS EFIAPI UefiMain(EFI_HANDLE imageHandle, EFI_SYSTEM_TABLE* systemTable)
{
	EFI_STATUS status = EFI_SUCCESS;

    EFI_FILE_PROTOCOL* root = NULL;
    status = OpenBootVolume(imageHandle, &root);
    if (EFI_ERROR(status))
    {
	    Print(L"Failed to OpenBootVolume: %r\n", status);
    }
	Print(L"OpenBootVolume.\n");

    VOID* kernelFile = NULL;
    UINTN kernelSize = 0;
	status = ReadFile(root, L"\\Canalotos\\closkrnl.exe", &kernelFile, &kernelSize);
    if (EFI_ERROR(status))
    {
        Print(L"Failed to ReadFile: %r\n", status);
    }
    Print(L"ReadFile.\n");
    Print(L"Kernel file size is %llu bytes\n", kernelSize);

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