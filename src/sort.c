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

StackStatus merge_sort_stack(Stack *st)
{
    if (st == NULL) return STACK_ERR_NULL;
    int n = stack_size(st);
    if (n <= 1) return STACK_OK;

    Stack *left = stack_create();
    Stack *right = stack_create();
    if (left == NULL || right == NULL)
    {
        stack_free(left);
        stack_free(right);
        return STACK_ERR_ALLOC;
    }

    int mid = n / 2;
    int val = 0;
    for (int i = 0; i < mid; i++)
    {
        stack_pop(st, &val);
        if (stack_push(left, val) != STACK_OK)
        {
            stack_free(left);
            stack_free(right);
            return STACK_ERR_ALLOC;
        }
    }
    while (stack_pop(st, &val) == STACK_OK)
    {
        if (stack_push(right, val) != STACK_OK)
        {
            stack_free(left);
            stack_free(right);
            return STACK_ERR_ALLOC;
        }
    }

    StackStatus status = merge_sort_stack(left);
    if (status != STACK_OK)
    {
        stack_free(left);
        stack_free(right);
        return status;
    }
    status = merge_sort_stack(right);
    if (status != STACK_OK)
    {
        stack_free(left);
        stack_free(right);
        return status;
    }

    Stack *merged = stack_create();
    if (merged == NULL)
    {
        stack_free(left);
        stack_free(right);
        return STACK_ERR_ALLOC;
    }

    while (!stack_is_empty(left) && !stack_is_empty(right))
    {
        int l_val = 0;
        int r_val = 0;
        stack_peek(left, &l_val);
        stack_peek(right, &r_val);
        if (l_val <= r_val)
        {
            stack_pop(left, &l_val);
            if (stack_push(merged, l_val) != STACK_OK)
            {
                stack_free(left);
                stack_free(right);
                stack_free(merged);
                return STACK_ERR_ALLOC;
            }
        }
        else
        {
            stack_pop(right, &r_val);
            if (stack_push(merged, r_val) != STACK_OK)
            {
                stack_free(left);
                stack_free(right);
                stack_free(merged);
                return STACK_ERR_ALLOC;
            }
        }
    }

    while (stack_pop(left, &val) == STACK_OK)
    {
        if (stack_push(merged, val) != STACK_OK)
        {
            stack_free(left);
            stack_free(right);
            stack_free(merged);
            return STACK_ERR_ALLOC;
        }
    }
    while (stack_pop(right, &val) == STACK_OK)
    {
        if (stack_push(merged, val) != STACK_OK)
        {
            stack_free(left);
            stack_free(right);
            stack_free(merged);
            return STACK_ERR_ALLOC;
        }
    }

    stack_free(left);
    stack_free(right);

    while (stack_pop(merged, &val) == STACK_OK)
    {
        if (stack_push(st, val) != STACK_OK)
        {
            stack_free(merged);
            return STACK_ERR_ALLOC;
        }
    }
    stack_free(merged);
    return STACK_OK;
}




