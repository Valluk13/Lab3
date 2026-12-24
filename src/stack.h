#ifndef STACK_H 
#define STACK_H 


typedef enum 
{
    STACK_OK = 0,
    STACK_ERR_NULL,
    STACK_ERR_ALLOC, 
    STACK_ERR_EMPTY
} StackStatus;

typedef struct Node 
{
    int value;
    struct Node *next; 
} Node;  

typedef struct Stack {
    Node *top;
    int size;
} Stack;

Stack *stack_create(void); 
void stack_free(Stack *st); 

const char *stack_status_to_string(StackStatus status); 

StackStatus stack_push(Stack *st, int value);
StackStatus stack_pop(Stack *st, int *out_val); 
StackStatus stack_peek(const Stack *st, int *out_val); 
int stack_is_empty(const Stack *st); 

int stack_size(const Stack *st);

#endif 
