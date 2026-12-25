#include "repetition_tester.cpp"
#include <alloca.h>
#include <cstddef>
#include <fcntl.h>
#include <filesystem>
#include <fstream>
#include <unistd.h>

typedef void read_overhead_function(repetition_tester *tester,
                                    FileContent *content);

static void ReadFRead(repetition_tester *tester, FileContent *content) {

  while (isTesting(tester)) {

    FILE *file = fopen(content->name, "rb");
    if (file) {
      char *buffer = Allocate(content);

      BeginTime(tester);
      fread(buffer, 1, content->size, file);
      EndTime(tester);

      Deallocate(content, buffer);
      fclose(file);
    }
  }
}

static void ReadIStream(repetition_tester *tester, FileContent *content) {

  while (isTesting(tester)) {

    std::ifstream file(content->name, std::ios::binary);
    if (file) {
      char *buffer = Allocate(content);

      BeginTime(tester);
      file.read(buffer, content->size);
      EndTime(tester);

      Deallocate(content, buffer);
      file.close();
    }
  }
}

static void ReadPOSIX(repetition_tester *tester, FileContent *content) {

  while (isTesting(tester)) {

    int file = open(content->name, O_RDONLY);
    if (file >= 0) {
      char *buffer = Allocate(content);

      BeginTime(tester);
      read(file, buffer, content->size);
      EndTime(tester);

      Deallocate(content, buffer);
      close(file);
    }
  }
}

static void WriteToAllBytes(repetition_tester *tester, FileContent *content) {
  while (isTesting(tester)) {
    char *buffer = Allocate(content);
    BeginTime(tester);
    for (u64 index = 0; index <= content->size; index++) {
      buffer[index] = (u8)index;
    }
    EndTime(tester);
    // CountBytes(tester, content->size);
    tester->ByteCount = content->size;
    Deallocate(content, buffer);
  }
}

extern "C" void MOVAllBytesASM(u64 Count, char *Data);
extern "C" void NOPAllBytesASM(u64 Count);
extern "C" void CMPAllBytesASM(u64 Count);
extern "C" void DECAllBytesASM(u64 Count);

static void MovAllBytes(repetition_tester *tester, FileContent *content) {
  while (isTesting(tester)) {

    char *buffer = Allocate(content);
    BeginTime(tester);
    MOVAllBytesASM(content->size, buffer);
    EndTime(tester);
    // CountBytes(tester, content->size);
    tester->ByteCount = content->size;
    Deallocate(content, buffer);
  }
}

static void NopAllBytes(repetition_tester *tester, FileContent *content) {
  while (isTesting(tester)) {
    char *buffer = Allocate(content);
    BeginTime(tester);
    NOPAllBytesASM(content->size);
    EndTime(tester);
    // CountBytes(tester, content->size);
    tester->ByteCount = content->size;
    Deallocate(content, buffer);
  }
}

static void CmpAllBytes(repetition_tester *tester, FileContent *content) {
  while (isTesting(tester)) {
    char *buffer = Allocate(content);
    BeginTime(tester);
    CMPAllBytesASM(content->size);
    EndTime(tester);
    // CountBytes(tester, content->size);
    tester->ByteCount = content->size;
    Deallocate(content, buffer);
  }
}

static void DecAllBytes(repetition_tester *tester, FileContent *content) {
  while (isTesting(tester)) {
    char *buffer = Allocate(content);
    BeginTime(tester);
    DECAllBytesASM(content->size);
    EndTime(tester);
    // CountBytes(tester, content->size);
    tester->ByteCount = content->size;
    Deallocate(content, buffer);
  }
}
