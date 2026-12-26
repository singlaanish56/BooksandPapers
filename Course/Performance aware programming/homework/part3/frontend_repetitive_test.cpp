

#include <cstdint>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/stat.h>

#define ArrayCount(Array) (sizeof(Array) / sizeof(Array[0]))

typedef uint8_t u8;
typedef uint64_t u64;
typedef uint32_t u32;
typedef double f64;

#include "read_overhead_tester.cpp"

typedef void ASMFunction(u64 Count, u8 *buffer);

extern "C" void NOP1AllBytesASM(u64 Count, u8 *buffer);
extern "C" void NOP3AllBytesASM(u64 Count, u8 *buffer);
extern "C" void NOP6AllBytesASM(u64 Count, u8 *buffer);
extern "C" void NOP9AllBytesASM(u64 Count, u8 *buffer);
// extern "C" void NOPAllBytesASM(u64 Count, char* buffer);

struct test_function {
  const char *Name;
  ASMFunction *Func;
};

test_function test_functions[] = {{"NOP1AllBytesASM", NOP1AllBytesASM},
                                  {"NOP3AllBytesASM", NOP3AllBytesASM},
                                  {"NOP6AllBytesASM", NOP6AllBytesASM},
                                  {"NOP9AllBytesASM", NOP9AllBytesASM}};

//{"fread", ReadFRead},
//{"istream", ReadIStream},
//{"posix", ReadPOSIX}};

int main(int argc, char *argv[]) {

  // infinite loop for the the tests
  // if (argc >= 2) {
  // FileContent file_data{};
  // file_data.name = argv[1];

  // struct stat Stat;
  // stat(file_data.name, &Stat);

  // file_data.size = Stat.st_size;
  // file_data.data = (char *)malloc(file_data.size);
  size_t count = 1 * 1024 * 1024 * 1024;
  u8 *Data = (u8 *)mmap(0, count, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (Data != MAP_FAILED) {
    repetition_tester testers[ArrayCount(test_functions)] = {};
    for (;;) {
      // loop over the functions of that are supposed to be tested
      for (u32 i = 0; i < ArrayCount(test_functions); ++i) {

        test_function func = test_functions[i];
        repetition_tester *tester = &testers[i];

        printf("\n--- %s ---\n", func.Name);
        InitializeParamForFunc(tester, count);

        while (isTesting(tester)) {
          BeginTime(tester);
          func.Func(count, Data);
          EndTime(tester);
          tester->ByteCount = count;
        }
      }
    }
  }
  munmap(Data, count);

  return 0;
}
