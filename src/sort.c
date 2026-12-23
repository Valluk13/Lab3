#include "sort.h"
#include <stddef.h>

StackStatus insertion_sort_stack(Stack *st)
{
    if (st == NULL) return STACK_ERR_NULL;
    if (stack_is_empty(st)) return STACK_OK;

    Stack *buffer = stack_create();
    if (buffer == NULL) return STACK_ERR_ALLOC;

    int current = 0;
    while (stack_pop(st, &current) == STACK_OK)
    {
        int top_val = 0;
        while (stack_peek(buffer, &top_val) == STACK_OK && top_val > current)
        {
            stack_pop(buffer, &top_val);
            if (stack_push(st, top_val) != STACK_OK)
            {
                stack_free(buffer);
                return STACK_ERR_ALLOC;
            }
        }
        if (stack_push(buffer, current) != STACK_OK)
        {
            stack_free(buffer);
            return STACK_ERR_ALLOC;
        }
    }

    while (stack_pop(buffer, &current) == STACK_OK)
    {
        if (stack_push(st, current) != STACK_OK)
        {
            stack_free(buffer);
            return STACK_ERR_ALLOC;
        }
    }

    stack_free(buffer);
    return STACK_OK;
}


