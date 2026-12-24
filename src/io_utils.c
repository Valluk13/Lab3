#include "io_utils.h"
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

void clean_stdin_fgets(void)
{
    char dummy[128];
    while (fgets(dummy, sizeof(dummy), stdin) != NULL)
    {
        if (strchr(dummy, '\n') != NULL)
        {
            break;
        }
    }
}

int read_int_safe(int *number)
{
    if (number == NULL)
    {
        fprintf(stderr, "Ошибка: передан нулевой указатель.\n");
        return -1;
    }
    char line[4096];
    if (fgets(line, sizeof(line), stdin) == NULL)
    {
        fprintf(stderr, "Ввод завершён (EOF).\n");
        return 0;
    }
    if (strchr(line, '\n') == NULL && !feof(stdin))
    {
        fprintf(stderr, "Ошибка: Вы ввели слишком большую строку! Попробуйте ещё раз!\n");
        clean_stdin_fgets();
        return -1;
    }

    char *ptr = line;
    char *endptr = NULL;
    errno = 0;
    while (*ptr == ' ' || *ptr == '\t') ptr++;
    long long num = strtoll(ptr, &endptr, 10);
    if (errno == ERANGE || num < INT_MIN || num > INT_MAX)
    {
        fprintf(stderr, "Ошибка: число слишком большое или маленькое для int.\n");
        return -1;
    }
    else if (ptr == endptr)
    {
        fprintf(stderr, "Ошибка: строка начинается не с цифр.\n");
        return -1;
    }

    while (*endptr == ' ' || *endptr == '\t' || *endptr == '\r') endptr++;
    if (*endptr != '\n' && *endptr != '\0')
    {
        fprintf(stderr, "Ошибка: в строке найдены символы помимо цифр.\n");
        return -1;
    }
    *number = (int)num;
    return 1;
}

int read_stack_line(FILE *fp, Stack *st)
{
    char line[4096];
    if (fp == NULL || st == NULL) return -1;
    if (fgets(line, sizeof(line), fp) == NULL) return 0;

    int count = 0;
    char *ptr = line;
    while (*ptr != '\0')
    {
        char *endptr = NULL;
        long num = strtol(ptr, &endptr, 10);
        if (endptr == ptr) break;
        if (stack_push(st, (int)num) != STACK_OK) return -1;
        count++;
        ptr = endptr;
    }
    return count > 0 ? 1 : -2;
}

int write_stack_to_stream(FILE *fp, Stack *st, int preserve_order)
{
    if (fp == NULL || st == NULL) return 0;
    Stack *buffer = stack_create();
    if (buffer == NULL) return 0;

    int val = 0;
    int first = 1;
    if (preserve_order)
    {
        while (stack_pop(st, &val) == STACK_OK)
        {
            stack_push(buffer, val);
        }
        while (stack_pop(buffer, &val) == STACK_OK)
        {
            fprintf(fp, "%s%d", first ? "" : " ", val);
            first = 0;
            stack_push(st, val);
        }
    }
    else
    {
        while (stack_pop(st, &val) == STACK_OK)
        {
            fprintf(fp, "%s%d", first ? "" : " ", val);
            first = 0;
            stack_push(buffer, val);
        }
        while (stack_pop(buffer, &val) == STACK_OK)
        {
            stack_push(st, val);
        }
    }
    fprintf(fp, "\n");
    stack_free(buffer);
    return 1;
}

int save_original_row(const char *filename, Stack *st)
{
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) return 0;
    int ok = write_stack_to_stream(fp, st, 1);
    fclose(fp);
    return ok;
}

int append_sorted_row(const char *filename, Stack *st)
{
    FILE *fp = fopen(filename, "a");
    if (fp == NULL) return 0;
    int ok = write_stack_to_stream(fp, st, 0);
    fclose(fp);
    return ok;
}

int print_stack(Stack *st, int preserve_order)
{
    return write_stack_to_stream(stdout, st, preserve_order);
}

int load_rows_from_file(const char *filename, Stack *orig, Stack *sorted)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return 0;
    int st1 = read_stack_line(fp, orig);
    int st2 = read_stack_line(fp, sorted);
    fclose(fp);
    return (st1 == 1 && st2 == 1) ? 1 : 0;
}


