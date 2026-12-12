#include <stdint.h>
#include <stdio.h>

struct decomposed_pointer_address {
  u16 Pml4Index;
  u16 DirectoryPtrIndex;
  u16 DirectoryIndex;
  u16 TableIndex;
  u32 Offset;
};

static decomposed_pointer_address decompose4Kpaging(void *ptr) {
  decomposed_pointer_address result = {};

  u64 address = (u64)ptr;
  result.Pml4Index = ((address >> 39) & 0x1ff);
  result.DirectoryPtrIndex = ((address >> 30) & 0x1ff);
  result.DirectoryIndex = ((address >> 21) & 0x1ff);
  result.TableIndex = ((address >> 12) & 0x1ff);
  result.Offset = ((address >> 0) & 0xfff);
  return result;
}
static decomposed_pointer_address decompose2MBpaging(void *ptr) {
  decomposed_pointer_address result = {};

  u64 address = (u64)ptr;
  result.Pml4Index = ((address >> 39) & 0x1ff);
  result.DirectoryPtrIndex = ((address >> 30) & 0x1ff);
  result.DirectoryIndex = ((address >> 21) & 0x1ff);
  result.Offset = ((address >> 0) & 0x1fffff);
  return result;
}

static decomposed_pointer_address decompose1GBpaging(void *ptr) {
  decomposed_pointer_address result = {};

  u64 address = (u64)ptr;
  result.Pml4Index = ((address >> 39) & 0x1ff);
  result.DirectoryPtrIndex = ((address >> 30) & 0x1ff);
  result.Offset = ((address >> 0) & 0x3fffffff);
  return result;
}

static void print(char const *label, decomposed_pointer_address address) {
  printf("%s", label);
  printf("|%3u|%3u|%3u|%3u|%10u|", address.Pml4Index, address.DirectoryPtrIndex,
         address.DirectoryIndex, address.TableIndex, address.Offset);
  printf("\n");
}
