#include "stack.h"
#include <stdlib.h>

const char *stack_status_to_string(StackStatus status) 
{
    switch (status) 
    {
        case STACK_OK: return "Успешно.";
        case STACK_ERR_NULL: return "Ошибка: передан нулевой указатель.";
        case STACK_ERR_ALLOC: return "Ошибка: не удалось выделить память.";
        case STACK_ERR_EMPTY: return "Ошибка: стек пуст.";
        default: return "Ошибка: неизвестный статус.";
    }
}

Stack *stack_create(void)
{
    Stack *st = malloc(sizeof(Stack));
    if (st == NULL) return NULL; 
    st->top = NULL; 
    return st;
}

void stack_free(Stack *st)
{
    if (st == NULL) return; 
    Node *cur = st->top; 
    while (cur != NULL)
    {
        Node *next_node = cur->next; 
        free(cur);
        cur = next_node;
    }
    st->top = NULL; 
    free(st); 
}

