#pragma once
#include "Logger.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define YarmOk 1
#define YarmFail -1

#define Malloc(Size)                                                           \
  ({                                                                           \
    void *Memory = malloc(Size);                                               \
    if (Memory == NULL) {                                                      \
      LogError("Failed to allocate %zu bytes of memory", Size);                \
    }                                                                          \
    memset(Memory, 0, Size);                                                   \
    Memory;                                                                    \
  })

#define Free(Pointer) free(Pointer)

#define StrDup(String) strcpy(Malloc(strlen(String) + 1), String)

enum {
  CpuReadPermission = 1 << 0,
  CpuWritePermission = 1 << 1,
  CpuExecutablePermission = 1 << 2,
  CpuPrivilegedPermission = 1 << 3,
  CpuAllNoPPermission = CpuReadPermission | CpuWritePermission |
      CpuExecutablePermission,
  CpuAllPPermission = CpuAllNoPPermission | CpuPrivilegedPermission
};

typedef struct {
  uint32_t R[64];
  uint32_t Cpsr;
} CpuType;

typedef struct {
  CpuType Context;
  size_t Entry;
  size_t HeapStart;
  size_t ProgramBreak;
  size_t CodeAddress;
  size_t CodeSize;
} ProcessType;

const char *Fopen(const char *FileName, const char *Mode, size_t *FileSize);
ProcessType *ParseElfFile(const char *File, size_t FileSize);
