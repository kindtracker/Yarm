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

#define StrDup(String) strcpy(Malloc(strlen(String) + 1), String)

const char *Fopen(const char *FileName, const char *Mode, size_t *FileSize);
