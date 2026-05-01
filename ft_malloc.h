#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <errno.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>


#define ERRNO_TO_STR(x) x == EACCES ? "EACCES"          :   \
                        x == EBADF ? "EBADF"            :   \
                        x == EAGAIN ? "EAGAIN"          :   \
                        x == EINVAL ? "EINVAL"          :   \
                        x == EEXIST ? "EEXIST"          :   \
                        x == ENFILE ? "ENFILE"          :   \
                        x == ENODEV ? "ENODEV"          :   \
                        x == ENOMEM ? "ENOMEM"          :   \
                        x == EOVERFLOW ? "EOVERFLOW"    :   \
                        x == EPERM ? "EPERM"            :   \
                        x == ETXTBSY ? "ETXTBSY"        :   \
                        "I don't recognize this error D:"


/* Heap helper macros*/
#define IS_HEAP_INIT        ( g_heap.tiny_chunks != NULL )
#define IS_HEAP_IN_ERROR    ( g_heap.tiny_chunks == MAP_FAILED || g_heap.small_chunks == MAP_FAILED )

#define IS_CHUNK_FREE(zone, index) (zone[index].memory_allocated == 0)

/* Memory related macros */
#define PAGE_SIZE                       sysconf(_SC_PAGESIZE)
#define CHUNKS_IN_ZONE                  100
#define TINY_MALLOCS_MAX_SIZE           64              /*TODO : define best size*/
#define KILO_BYTE                       1024
#define SMALL_MALLOCS_MAX_SIZE          KILO_BYTE       /*TODO : define best size, for now is 1 mb*/

#define TINY_MALLOCS_ZONE_SIZE          TINY_MALLOCS_MAX_SIZE * CHUNKS_IN_ZONE
#define SMALL_MALLOCS_ZONE_SIZE         SMALL_MALLOCS_MAX_SIZE * CHUNKS_IN_ZONE


#define PRIVATE static

typedef struct malloc_chunk
{
    size_t         memory_allocated;
    void*          mem;
}   s_malloc_chunk;

typedef struct big_malloc_chunk
{
    void*          next;
    void*          mem;
}   s_big_malloc_chunk;

typedef struct t_arena
{
    s_malloc_chunk*         tiny_chunks;   /*handles malloc allocations of bytes 1 to n (TODO : define the best n size)*/
    s_malloc_chunk*         small_chunks;  /*handles malloc allocations of bytes n+1 to m (TODO : define the best m size)*/
    s_big_malloc_chunk*     big_chunks;     /*list of chunks of bytes m + 1, these chunks are created directly by calling mmap*/
}   s_arena;


void* my_malloc(size_t size);