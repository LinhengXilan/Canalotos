/**
 * @file Include/File.h
 * @author LinhengXilan
 * @version 0.0.0.4
 * @date 2026-12-9
 */

#ifndef FILE_H
#define FILE_H

#include <Uefi.h>
#include <Protocol/SimpleFileSystem.h>

/**
 * @brief 打开Boot卷。
 * @param [in]  imageHandle 镜像句柄。
 * @param [OUT] root        打开的卷。
 *
 * @retval EFI_SUCCESS           成功打开启动卷。
 * @retval EFI_INVALID_PARAMETER 函数参数为空。
 * @retval EFI_NOT_FOUND         未找到启动卷。
 */
EFI_STATUS OpenBootVolume(IN EFI_HANDLE imageHandle, OUT EFI_FILE_PROTOCOL** root);

/**
 * @brief 读取文件到指定缓冲区
 * 
 * @param [in]  root       打开的卷。
 * @param [in]  path       要打开的文件路径。
 * @param [out] buffer     文件缓冲区的指针。
 * @param [out] bufferSize 文件大小的指针。
 * 
 * @retval EFI_SUCCESS           成功读取文件。
 * @retval EFI_INVALID_PARAMETER 函数参数为空。
 * @retval EFI_OUT_OF_RESOURCES  文件名过长。\n
 *                               文件缓冲区分配失败。
 * @retval EFI_NOT_FOUND         文件未找到或文件为空。
 * @retval EFI_LOAD_ERROR        要读取的文件过大。
 */
EFI_STATUS ReadFile(IN EFI_FILE_PROTOCOL* root, IN CONST CHAR16* path, OUT VOID** buffer, OUT UINTN* bufferSize);

#endif