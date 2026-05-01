#include "ft_malloc.h"

s_arena g_heap; /*global memory is 0 initialized by default*/

PRIVATE void handle_tiny_chunks_initialization()
{
    g_heap.tiny_chunks     = mmap(NULL, TINY_MALLOCS_ZONE_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    for (uint32_t i = 0; i < CHUNKS_IN_ZONE; i++)
    {
        g_heap.tiny_chunks[i].memory_allocated = 0; /*0 init the memory used, this means the chunk is free*/
        g_heap.tiny_chunks[i].mem = &g_heap.tiny_chunks[i] + sizeof(g_heap.small_chunks->memory_allocated); /*this is the memory returned to the user, we skip the bytes reserved for the information*/
    }

}


PRIVATE void handle_small_chunks_initialization()
{
    g_heap.small_chunks     = mmap(NULL, SMALL_MALLOCS_ZONE_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    for (uint32_t i = 0; i < CHUNKS_IN_ZONE; i++)
    {
        g_heap.small_chunks[i].memory_allocated = 0; /*0 init the memory used, this means the chunk is free*/
        g_heap.small_chunks[i].mem = &g_heap.small_chunks[i] + sizeof(g_heap.small_chunks->memory_allocated); /*this is the memory returned to the user, we skip the bytes reserved for the information*/
    }

}

PRIVATE void handle_heap_initialization()
{
    
    handle_tiny_chunks_initialization();

    handle_small_chunks_initialization();

}

PRIVATE void* handle_tiny_mallocs(size_t size)
{
    for (uint32_t i = 0; i < CHUNKS_IN_ZONE; i++)
    {
        if (IS_CHUNK_FREE(g_heap.tiny_chunks, i)) /*found the free chunk, return it*/
        {
            g_heap.tiny_chunks[i].memory_allocated = size;
            return(g_heap.tiny_chunks[i].mem);
        }
    }
    
    errno = ENOMEM; /*set the error to ENOMEM*/

    return (NULL);
}


PRIVATE void* handle_small_mallocs(size_t size)
{
    for (uint32_t i = 0; i < CHUNKS_IN_ZONE; i++)
    {
        if (IS_CHUNK_FREE(g_heap.small_chunks, i)) /*found the free chunk, return it*/
        {
            g_heap.small_chunks[i].memory_allocated = size;
            return(g_heap.small_chunks[i].mem);
        }
    }
    
    errno = ENOMEM; /*set the error to ENOMEM*/

    return (NULL);
}

PRIVATE void* handle_big_mallocs(size_t size)
{
    s_big_malloc_chunk* ptr = g_heap.big_chunks;

    void* memory_to_return = NULL;
    size_t size_to_allocate = size < PAGE_SIZE ? PAGE_SIZE : ((size / PAGE_SIZE) + 1) * PAGE_SIZE;

    if (ptr == NULL)
    {
        ptr = mmap(NULL, size_to_allocate, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
        if (ptr == MAP_FAILED)
        {
            return (NULL);
        }
        ptr->mem = (void*)ptr + sizeof(g_heap.big_chunks->next);
        ptr->next = NULL;
    }
    else
    {
        while(ptr->next != NULL)
        {
            ptr = ptr->next;
        }

        ptr->next = mmap(NULL, size_to_allocate, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
        if (ptr->next == MAP_FAILED)
        {
            return (NULL);
        }
        ptr->mem = (void*)ptr->next + sizeof(g_heap.big_chunks->next);
        ptr->next = NULL;
    }
    
    return (ptr->mem);
}

PRIVATE void* handle_mem_allocation(size_t size)
{
    void* ret = NULL;

    if (size <= TINY_MALLOCS_MAX_SIZE)
    {
        ret = handle_tiny_mallocs(size);
    }
    else if (size <= SMALL_MALLOCS_MAX_SIZE)
    {
        ret = handle_small_mallocs(size);
    }
    else
    {
        ret = handle_big_mallocs(size);
    }

    return (ret);
}

void* my_malloc(size_t size)
{
    if (!IS_HEAP_INIT)
    {
        handle_heap_initialization();
    }

    if (IS_HEAP_IN_ERROR)
    {
        return(NULL);
    }

    void* result = handle_mem_allocation(size);

    return(result);
}
