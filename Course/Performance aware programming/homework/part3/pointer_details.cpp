#include <stdint.h>
#include <stdio.h>
#include <sys/mman.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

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

int main(void) {
  for (int index = 0; index < 16; index++) {

    void *pointer = (u8 *)mmap(0, 1024 * 1024, PROT_READ | PROT_WRITE,
                               MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    u64 address = (u64)pointer;

    print("4K paging", decompose4Kpaging(pointer));
    print("2MB paging", decompose2MBpaging(pointer));
    print("1GB paging", decompose1GBpaging(pointer));
    printf("\n");
  }
}
