#include <cstdint>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/resource.h>

#define ArrayCount(Array) (sizeof(Array) / sizeof(Array[0]))

typedef uint8_t u8;
typedef uint64_t u64;
typedef uint32_t u32;
typedef double f64;

#include "platform_metrics.cpp"
int main(int argc, char *argv[]){
     if(argc==2){
         u64 pagesize=4096;
         u64 pagecount=atol(argv[1]);
         u64 totalsize=pagecount*pagesize;

         printf("Page Count, Touch Count, Fault Count, Extra Count\n");

         for(u64 touchcount=0; touchcount<=pagecount; touchcount++){
             u64 touchsize = touchcount * pagesize;
             u8* data = (u8*)mmap(0, totalsize, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
             if(data!=MAP_FAILED){
                 madvise(data, totalsize, MADV_NOHUGEPAGE);
                 u64 startpagecount=ReadOSPageFault();
                 for(u64 index=0;index<touchsize;index++){
                     data[index]=(u8)index;
                 }
                 u64 endpagecount=ReadOSPageFault();
                 u64 pagefault = endpagecount-startpagecount;
                 printf("%llu,%llu,%llu,%lld\n",
                        (unsigned long long)pagecount,
                        (unsigned long long)touchcount,
                        (unsigned long long)pagefault,
                        (long long)pagefault - (long long)touchcount);
             }

             munmap(data,totalsize);
         }
     }else{
          fprintf(stderr, "Usage: %s [# of 4k pages to allocate]\n", argv[0]);
     }
}