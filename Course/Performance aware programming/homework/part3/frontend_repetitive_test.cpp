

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

// #include "platform_metrics.cpp"
#include "read_overhead_tester.cpp"

typedef void ASMFunction(u64 Count, u8 *buffer);

// extern "C" void NOP1AllBytesASM(u64 Count, u8 *buffer);
// extern "C" void NOP3AllBytesASM(u64 Count, u8 *buffer);
// extern "C" void NOP6AllBytesASM(u64 Count, u8 *buffer);
// extern "C" void NOP9AllBytesASM(u64 Count, u8 *buffer);
extern "C" void ConditionalASM(u64 Count, u8 *buffer);

struct test_function {
  const char *Name;
  ASMFunction *Func;
};

test_function test_functions[] = {//{"NOP1AllBytesASM", NOP1AllBytesASM},
                                  //{"NOP3AllBytesASM", NOP3AllBytesASM},
                                  //{"NOP6AllBytesASM", NOP6AllBytesASM},
                                  {"ConditionalASM", ConditionalASM}};

enum branch_pattern {
  BranchPattern_NeverTaken,
  BranchPattern_AlwaysTaken,
  BranchPattern_Taken2,
  BranchPattern_Taken3,
  BranchPattern_Taken4,
  BranchPattern_CRTRandom,
  BranchPattern_OSRandom,

  BranchPattern_Count,
};

static char const *FillTheBufferWithBranchPattern(branch_pattern branchPattern,
                                                  u64 Count, u8 *Buffer) {
  char const *PatternName = "UNKNOWN";

  if (branchPattern == BranchPattern_OSRandom) {
    PatternName = "OSRandom";
    FillWithRandomBytes(Count, Buffer);
  } else {

    for (u64 index = 0; index < Count; index++) {

      u8 Value = 0;

      switch (branchPattern) {

      case BranchPattern_NeverTaken: {
        Value = 0;
        PatternName = "NeverTaken";
      } break;
      case BranchPattern_AlwaysTaken: {
        Value = 1;
        PatternName = "AlwaysTaken";
      } break;
      case BranchPattern_Taken2: {
        Value = ((index % 2) == 0);
        PatternName = "Taken2";
      } break;
      case BranchPattern_Taken3: {
        Value = ((index % 3) == 0);
        PatternName = "Taken3";
      } break;
      case BranchPattern_Taken4: {
        Value = ((index % 4) == 0);
        PatternName = "Taken4";
      } break;
      case BranchPattern_CRTRandom: {
        Value = (u8)rand();
        PatternName = "CRTRandom";
      } break;
      default: {
        fprintf(stderr, "Unrecognized branch pattern.\n");
      } break;
      }

      Buffer[index] = Value;
    }
  }

  return PatternName;
}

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
    repetition_tester testers[BranchPattern_Count][ArrayCount(test_functions)] =
        {};
    for (;;) {

      for (u32 pattern = 0; pattern < BranchPattern_Count; pattern++) {
        char const *PatternName = FillTheBufferWithBranchPattern(
            (branch_pattern)pattern, count, Data);

        // loop over the functions of that are supposed to be tested
        for (u32 i = 0; i < ArrayCount(test_functions); ++i) {

          test_function func = test_functions[i];
          repetition_tester *tester = &testers[pattern][i];

          printf("\n--- %s, %s ---\n", func.Name, PatternName);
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
  }
  munmap(Data, count);

  return 0;
}
