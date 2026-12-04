/**
 * @file UefiMain.cpp
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 */

#include <Library/UefiApplicationEntryPoint.h>
#include <Library/UefiLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>

EFI_STATUS EFIAPI UefiMain(EFI_HANDLE imageHandle, EFI_SYSTEM_TABLE* systemTable)
{
    Print(L"Canalotos Clboot: alive\n");
    while (true)
    {
        
    }
    return EFI_SUCCESS;
}

VOID EFIAPI ProcessLibraryConstructorList(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE* SystemTable)
{
    EFI_STATUS  Status;

    Status = UefiBootServicesTableLibConstructor(ImageHandle, SystemTable);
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