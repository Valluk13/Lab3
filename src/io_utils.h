#ifndef IO_UTILS_H
#define IO_UTILS_H

#include <stdio.h>
#include "stack.h"


void clean_stdin_fgets(void); 
int read_int_safe(int *number); 
int read_stack_line(FILE *fp, Stack *st); 

int save_original_row(const char *filename, Stack *st);
int append_sorted_row(const char *filename, Stack *st);
int print_stack(Stack *st, int preserve_order);
int load_rows_from_file(const char *filename, Stack *orig, Stack *sorted);

int load_stack_from_file(const char *filename, Stack *st);

#endif 
