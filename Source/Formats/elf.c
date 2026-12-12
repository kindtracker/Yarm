#include "Yarm.h"
#include <elf.h>

ProcessType *ParseElfFile(const char *File, size_t FileSize) {
  if (File == NULL || FileSize < sizeof(Elf32_Ehdr)) {
    LogError("Invalid ELF (File too small)");
    return NULL;
  }

  ProcessType *Process = Malloc(sizeof(ProcessType));
  if (Process == NULL) {
    LogError("Failed to allocate process");
    return NULL;
  }

  memset(Process, 0, sizeof(ProcessType));

  const Elf32_Ehdr *Header = (const Elf32_Ehdr *)File;

  if (memcmp(Header->e_ident, ELFMAG, SELFMAG) != 0) {
    LogError("Invalid ELF (Bad magic)");
    goto Failure;
  }

  if (Header->e_ident[EI_CLASS] != ELFCLASS32) {
    LogError("Invalid ELF (Not 32-bit)");
    goto Failure;
  }

  if (Header->e_ident[EI_DATA] != ELFDATA2LSB) {
    LogError("Invalid ELF (Not little-endian)");
    goto Failure;
  }

  if (Header->e_type != ET_EXEC) {
    LogError("Invalid ELF (Not executable)");
    goto Failure;
  }

  if (Header->e_machine != EM_ARM) {
    LogError("Invalid ELF (Not ARM)");
    goto Failure;
  }

  if (Header->e_version != EV_CURRENT ||
      Header->e_ident[EI_VERSION] != EV_CURRENT) {
    LogError("Invalid ELF (Unsupported version)");
    goto Failure;
  }

  if (Header->e_ehsize != sizeof(Elf32_Ehdr) ||
      Header->e_phentsize != sizeof(Elf32_Phdr)) {
    LogError("Invalid ELF (Invalid header size)");
    goto Failure;
  }

  if (Header->e_phnum == 0 || Header->e_phoff > FileSize ||
      Header->e_phnum > (FileSize - Header->e_phoff) / sizeof(Elf32_Phdr)) {
    LogError("Invalid ELF (Invalid program header table)");
    goto Failure;
  }

  const Elf32_Phdr *Phdr = (const Elf32_Phdr *)(File + Header->e_phoff);

  uint64_t MinAddress = UINT64_MAX;
  uint64_t MaxAddress = 0;

  for (int Idx = 0; Idx < Header->e_phnum; Idx++) {
    const Elf32_Phdr *Ph = &Phdr[Idx];

    if (Ph->p_type != PT_LOAD || Ph->p_memsz == 0) {
      continue;
    }

    if (Ph->p_filesz > Ph->p_memsz || Ph->p_offset > FileSize ||
        Ph->p_filesz > FileSize - Ph->p_offset) {
      LogError("Invalid ELF (Invalid load segment)");
      goto Failure;
    }

    uint64_t SegmentEnd = (uint64_t)Ph->p_vaddr + Ph->p_memsz;

    if (SegmentEnd > UINT32_MAX + UINT64_C(1)) {
      LogError("Invalid ELF (Segment address overflow)");
      goto Failure;
    }

    uint64_t Address = Ph->p_vaddr & ~UINT64_C(0xfff);
    uint64_t End = (SegmentEnd + 0xfff) & ~UINT64_C(0xfff);

    if (Address < MinAddress) {
      MinAddress = Address;
    }

    if (End > MaxAddress) {
      MaxAddress = End;
    }
  }

  if (MinAddress == UINT64_MAX || MaxAddress <= MinAddress ||
      MaxAddress > UINT32_MAX + UINT64_C(1)) {
    LogError("Invalid ELF (No valid loadable segments)");
    goto Failure;
  }

  /*if (CpuMemoryMap(Process->Context, MinAddress, MaxAddress,
                   CpuAllNoPPermission) != 0) {
    LogError("Failed to map ELF memory");
    goto Failure;
  }*/

  uint8_t ZeroBuffer[4096] = {0};

  for (int Idx = 0; Idx < Header->e_phnum; Idx++) {
    const Elf32_Phdr *Ph = &Phdr[Idx];

    if (Ph->p_type != PT_LOAD || Ph->p_memsz == 0) {
      continue;
    }

    if (Ph->p_filesz > 0) {
      CpuMemoryWriteBytes(Process->Context, Ph->p_vaddr,
                          (const uint8_t *)File + Ph->p_offset, Ph->p_filesz);
    }

    uint64_t BssAddress = (uint64_t)Ph->p_vaddr + Ph->p_filesz;
    size_t BssSize = Ph->p_memsz - Ph->p_filesz;

    while (BssSize > 0) {
      size_t Chunk =
          BssSize < sizeof(ZeroBuffer) ? BssSize : sizeof(ZeroBuffer);

      CpuMemoryWriteBytes(Process->Context, BssAddress, ZeroBuffer, Chunk);

      BssAddress += Chunk;
      BssSize -= Chunk;
    }
  }

  const Elf32_Shdr *Sections = (const Elf32_Shdr *)(File + Header->e_shoff);
  const Elf32_Shdr *StringSection = &Sections[Header->e_shstrndx];
  const char *StringTable = File + StringSection->sh_offset;

  uint32_t CodeAddress = 0;
  uint32_t CodeSize = 0;

  for (int Idx = 0; Idx < Header->e_shnum; Idx++) {
    const Elf32_Shdr *Section = &Sections[Idx];
    const char *Name = StringTable + Section->sh_name;

    if (strcmp(Name, ".text") == 0) {
      Process->CodeAddress = Section->sh_addr;
      Process->CodeSize = Section->sh_size;
      break;
    }
  }

  bool EntryValid = false;

  for (int Idx = 0; Idx < Header->e_phnum; Idx++) {
    const Elf32_Phdr *Ph = &Phdr[Idx];

    if (Ph->p_type == PT_LOAD && (Ph->p_flags & PF_X) &&
        Header->e_entry >= Ph->p_vaddr &&
        (uint64_t)Header->e_entry < (uint64_t)Ph->p_vaddr + Ph->p_memsz) {
      EntryValid = true;
      break;
    }
  }

  if (!EntryValid) {
    LogError("Invalid ELF (Entry point is not executable)");
    goto Failure;
  }

  Process->Entry = Header->e_entry;
  Process->HeapStart = MaxAddress;
  Process->ProgramBreak = MaxAddress;

  return Process;

Failure:
  Free(Process);
  return NULL;
}
