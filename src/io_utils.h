#ifndef IO_UTILS_H
#define IO_UTILS_H

#include <stdio.h>
#include "stack.h"


void clean_stdin_fgets(void); 
int read_int_safe(int *number); 
int read_stack_line(FILE *fp, Stack *st); 

#endif 
