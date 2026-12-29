#ifndef RVL_SDK_PUBLIC_NAND_H
#define RVL_SDK_PUBLIC_NAND_H
#ifdef __cplusplus
extern "C" {
#endif

#include <revolution/NAND/NANDCheck.h>
#include <revolution/NAND/NANDCore.h>
#include <revolution/NAND/NANDOpenClose.h>
#include <revolution/NAND/nand.h>

s32 NANDPrivateGetStatus(const char* path, NANDStatus* stat);
s32 NANDSecretGetUsage(const char* path, u32* blocks, u32* inodes);

#ifdef __cplusplus
}
#endif
#endif
