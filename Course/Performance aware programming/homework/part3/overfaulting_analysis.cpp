#include <cstdint>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/stat.h>

#define ArrayCount(Array) (sizeof(Array) / sizeof(Array[0]))

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint64_t u64;
typedef uint32_t u32;
typedef double f64;

#include "decompose_pointer.cpp"
#include "platform_metrics.cpp"
int main(int argc, char *argv[]) {

  u64 pagesize = 4096;
  u64 pagecount = 16384;
  u64 totalsize = pagecount * pagesize;

  u8 *data = (u8 *)mmap(0, totalsize, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (data != MAP_FAILED) {
    madvise(data, totalsize, MADV_NOHUGEPAGE);

    print("Buffer Base: ", decompose4Kpaging(data));
    printf("\n");

    u64 startfaultcount = ReadOSPageFault();
    u64 priorPageFaultCount = 0;
    u64 priorPageIndex = 0;

    // printf("Page Count, Touch Count, Fault Count, Extra Count\n");

    for (u64 pageindex = 0; pageindex < pagecount; pageindex++) {
      data[totalsize - 1 - pagesize * pageindex] = (u8)pageindex;
      u64 endfaultcount = ReadOSPageFault();

      u64 overfaultcount = (endfaultcount - startfaultcount) - pageindex;
      if (overfaultcount > priorPageFaultCount) {

        printf("Page %lu: %lu extra faults (%lu pages since the last increase)",
               pageindex, overfaultcount, (pageindex - priorPageIndex));
        if (pageindex > 0) {
          print("     previous pointer :",
                decompose4Kpaging(data + totalsize - 1 -
                                  pagesize * (pageindex - 1)));
        }

        print("     cuurent pointer :",
              decompose4Kpaging(data + totalsize - 1 - pagesize * pageindex));
        priorPageFaultCount = overfaultcount;
        priorPageIndex = pageindex;
      }
    }

    munmap(data, totalsize);
  }
}
