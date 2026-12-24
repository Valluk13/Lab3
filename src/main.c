#include <stdio.h>
#include <string.h>
#include "stack.h"
#include "sort.h"
#include "io_utils.h"

#define DATA_FILE "data.txt"

int run_file_mode(const char *filename)
{
    Stack *orig = stack_create();
    Stack *sorted = stack_create();
    if (orig == NULL || sorted == NULL)
    {
        fprintf(stderr, "%s\n", stack_status_to_string(STACK_ERR_ALLOC));
        stack_free(orig);
        stack_free(sorted);
        return 1;
    }

    int rows = load_rows_from_file(filename, orig, sorted);
    if (rows == 0)
    {
        fprintf(stderr, "Ошибка: не удалось открыть или прочитать файл '%s'.\n", filename);
        stack_free(orig);
        stack_free(sorted);
        return 1;
    }

    if (rows == 2)
    {
        printf("Предыдущий введённый ряд: ");
        print_stack(orig, 1);
        printf("Отсортированный ряд: ");
        print_stack(sorted, 1);
    }
    else
    {
        printf("Предыдущий введённый ряд: ");
        print_stack(orig, 1);

        StackStatus status = insertion_sort_stack(orig);
        if (status != STACK_OK)
        {
            fprintf(stderr, "%s\n", stack_status_to_string(status));
            stack_free(orig);
            stack_free(sorted);
            return 1;
        }
        printf("Отсортированный ряд: ");
        print_stack(orig, 0);
    }

    stack_free(orig);
    stack_free(sorted);
    return 0;
}

int ask_repeat(void)
{
    int repeat = 0;
    while (1)
    {
        puts("\nХотите повторить работу? (1 - да, 0 - выход):");
        int state = read_int_safe(&repeat);
        if (state == 0) return 0;
        if (state == -1) continue;
        if (repeat == 0 || repeat == 1) return repeat;
        fprintf(stderr, "Ошибка: введите 1 (да) или 0 (выход).\n");
    }
}

int main(int argc, char *argv[])
{
    if (argc == 3 && strcmp(argv[1], "--file") == 0)
    {
        return run_file_mode(argv[2]);
    }
    if (argc != 1)
    {
        fprintf(stderr, "Использование: %s [--file <имя_файла>]\n", argv[0]);
        return 1;
    }

    int repeat = 1;
    do {
        puts("\n=========================================");
        puts("       СОРТИРОВКА СТЕКА (Лаба №3)");
        puts("=========================================");
        puts("Введите целые числа через пробел:");

        Stack *st = stack_create();
        if (st == NULL)
        {
            fprintf(stderr, "%s\n", stack_status_to_string(STACK_ERR_ALLOC));
            return 1;
        }

        int state = read_stack_line(stdin, st);
        if (state == 0)
        {
            puts("Ввод завершён (EOF).");
            stack_free(st);
            break;
        }
        if (state == 1)
        {
            if (!save_original_row(DATA_FILE, st))
            {
                fprintf(stderr, "Ошибка: не удалось записать исходный ряд в файл '%s'.\n", DATA_FILE);
            }
            printf("Исходный ряд: ");
            print_stack(st, 1);

            StackStatus status = insertion_sort_stack(st);
            if (status != STACK_OK)
            {
                fprintf(stderr, "%s\n", stack_status_to_string(status));
            }
            else
            {
                if (!append_sorted_row(DATA_FILE, st))
                {
                    fprintf(stderr, "Ошибка: не удалось дописать отсортированный ряд в файл '%s'.\n", DATA_FILE);
                }
                printf("Отсортированный ряд: ");
                print_stack(st, 0);
                printf("Результат сохранён в файл: %s\n", DATA_FILE);
            }
        }
        else if (state == -1)
        {
            fprintf(stderr, "Ошибка: пустой ввод. Введите хотя бы одно целое число.\n");
        }
        else if (state == -2)
        {
            fprintf(stderr, "Ошибка: в вводе найдены недопустимые символы (нужны только целые числа).\n");
        }
        else if (state == -3)
        {
            fprintf(stderr, "Ошибка: число выходит за пределы типа int.\n");
        }
        else
        {
            fprintf(stderr, "%s\n", stack_status_to_string(STACK_ERR_ALLOC));
        }

        stack_free(st);
        repeat = ask_repeat();
    } while (repeat == 1);

    puts("Программа успешно завершила работу.");
    return 0;
}


