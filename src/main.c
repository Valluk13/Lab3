#include <stdio.h> 
#include <stdlib.h>
#include "stack.h"


int main(void) 
{
    char line[4096];
    puts("Введите целые числа через пробел:");
    if (fgets(line, sizeof(line), stdin) == NULL) return 0;

    Stack *st = stack_create();
    if (st == NULL) 
    {
        fprintf(stderr, "%s\n", stack_status_to_string(STACK_ERR_ALLOC)); 
        return 1; 
    }
    char *ptr = line; 
    while (*ptr != '\0')
    {
        char *endptr = NULL;
        long num = strtol(ptr, &endptr, 10);
        if (endptr == ptr) break; 
        stack_push(st, (int)num);
        ptr = endptr; 
    }
    printf("Элементы в стеке (сверху вниз): ");
    int val = 0;
    while (stack_pop(st, &val) == STACK_OK)
    {
        printf("%d ", val);
    }
    printf("\n");

    stack_free(st); 
    return 0;
}