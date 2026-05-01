#include "ft_malloc.h"

int main(void)
{
    uint32_t i = 0;

    char* str1 = my_malloc(TINY_MALLOCS_MAX_SIZE);
    char* str2 = my_malloc(SMALL_MALLOCS_MAX_SIZE);
    char* str3 = my_malloc(SMALL_MALLOCS_MAX_SIZE  * 2);
    


    for (i = 0; i < TINY_MALLOCS_MAX_SIZE; i++)
    {
        str1[i] = 0;
    }

    for (i = 0; i < SMALL_MALLOCS_MAX_SIZE; i++)
    {
        str2[i] = 0;
    }

    for (i = 0; i < (SMALL_MALLOCS_MAX_SIZE * 2) - 1; i++)
    {
        str3[i] = 0;
    }

    for (i = 0; i < TINY_MALLOCS_MAX_SIZE - 1; i++)
    {
        str1[i] = '1';
    }

    for (i = 0; i < SMALL_MALLOCS_MAX_SIZE - 1; i++)
    {
        str2[i] = '2';
    }

    for (i = 0; i < (SMALL_MALLOCS_MAX_SIZE * 2); i++)
    {
        str3[i] = '3';
    }


    printf("-----------------------------------printing str1-----------------------------------\n");
    printf("%s", str1);
    printf("\n-----------------------------------end of str1-----------------------------------\n");

    printf("-----------------------------------printing str2-----------------------------------\n");
    printf("%s", str2);
    printf("\n-----------------------------------end of str2-----------------------------------\n");

    printf("-----------------------------------printing str3-----------------------------------\n");
    printf("%s", str3);
    printf("\n-----------------------------------end of str3-----------------------------------\n");
    return(0);
}