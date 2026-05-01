# ft_malloc
Malloc implementation

Requirements 

1) You are allowed one global variable to manage your allocations and one for thread-safety.

2) You must handle errors carefully. In no way can your functions lead to undefined behavior or segfaults.

3) Functions allowed for mandatory part 
    ◦ mmap(2)
    ◦ munmap(2)
    ◦ getpagesize under OSX or sysconf(_SC_PAGESIZE) under linux
    ◦ getrlimit(2)
    ◦ The authorized functions within your libft (write(2) for example) 
    ◦ The functions from libpthread
    ◦ All the functions in your libft


4) You must rewrite the following libc functions malloc(3), free(3) and realloc(3).

5) Your functions will be prototyped like the system ones:
        void free(void *ptr);
        void *malloc(size_t size);
        void *realloc(void *ptr, size_t size)

6) malloc() function allocates “size” bytes of memory and returns a pointer to the
allocated memory.

7) realloc() function tries to change the size of the allocation pointed to by “ptr”
to “size”, and returns “ptr”. If there is not enough room to enlarge the memory
allocation pointed to by ptr, realloc() creates a new allocation, copies as much of
the old data pointed to by “ptr” as will fit to the new allocation, frees the old
allocation, and returns a pointer to the allocated memory.

8) free() function deallocates the memory allocation pointed to by ptr. If ptr
is a NULL pointer, no operation is performed.

9) If there is an error, the malloc() and realloc() functions return a NULL pointer.

10) You must use the mmap(2) and munmap(2) system calls to request and return memory zones to the system.

11) You must manage your own memory allocations for the internal functioning of your project without using the libc malloc function.

12) You must limit the number of calls to mmap() and munmap().

13) You have to “pre-allocate” some memory zones to store your “small” and “medium” malloc.

14) The size of the small and medium zones must be a multiple of getpagesize() under macOS or sysconf(_SC_PAGESIZE) under Linux.

15) Each zone must contain at least 100 allocations.

        ◦ “TINY” mallocs, from 1 to n bytes, will be stored in N bytes big zones.
        ◦ “SMALL” mallocs, from (n+1) to m bytes, will be stored in M bytes big zones.
        ◦ “LARGE” mallocs, from (m + 1) bytes and above, will be allocated outside the standard     memory zones. This means they will be handled using mmap()

16) It’s up to you to define the size of n, m, N and M.

17) You must write a function that allows visualization of the state of the allocated memory zones. It needs to be prototyped as follows:
    void show_alloc_mem();

The visual will be formatted by increasing addresses such as:
    TINY : 0xA0000
    0xA0020 - 0xA004A : 42 bytes
    0xA006A - 0xA00BE : 84 bytes
    SMALL : 0xAD000
    0xAD020 - 0xADEAD : 3725 bytes
    LARGE : 0xB0000
    0xB0020 - 0xBBEEF : 48847 bytes
    Total : 52698 bytes

18) You must properly align the memory returned by your malloc