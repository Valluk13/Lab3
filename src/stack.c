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
    st->size = 0;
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
    st->size = 0;
    free(st); 
}

StackStatus stack_push(Stack *st, int value)
{
    if (st == NULL) return STACK_ERR_NULL;

    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) return STACK_ERR_ALLOC; 

    new_node->value = value; 
    new_node->next = st->top; 
    st->top = new_node; 
    st->size++;
    return STACK_OK; 
}

StackStatus stack_pop(Stack *st, int *out_val)
{
    if (st == NULL) return STACK_ERR_NULL;

    if (st->top == NULL) return STACK_ERR_EMPTY; 

    Node *node = st->top; 
    if (out_val != NULL) *out_val = node->value; 
    st->top = node->next; 
    st->size--;
    free(node); 
    node = NULL;
    return STACK_OK; 
}

StackStatus stack_peek(const Stack *st, int *out_val)
{
    if (st == NULL) return STACK_ERR_NULL;

    if (st->top == NULL) return STACK_ERR_EMPTY; 

    if (out_val != NULL) *out_val = st->top->value;
    return  STACK_OK;
}

int stack_is_empty(const Stack *st)
{
    return (st == NULL || st->top == NULL) ? 1 : 0;
}


int stack_size(const Stack *st)
{
    if (st == NULL) return 0;
    return st->size;
}


