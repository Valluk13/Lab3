#include <stdio.h>
#include <string.h>
#include "stack.h"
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

    if (!load_rows_from_file(filename, orig, sorted))
    {
        fprintf(stderr, "Ошибка: не удалось открыть или прочитать файл '%s'.\n", filename);
        stack_free(orig);
        stack_free(sorted);
        return 1;
    }

    printf("Предыдущий введённый ряд: ");
    print_stack(orig);
    printf("Отсортированный ряд: ");
    print_stack(sorted);

    stack_free(orig);
    stack_free(sorted);
    return 0;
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
        int state = read_stack_line(stdin, st);
        if (state == 0)
        {
            stack_free(st);
            break;
        }
        if (state == 1)
        {
            save_original_row(DATA_FILE, st);
            printf("Исходный ряд: ");
            print_stack(st);
        }
        else
        {
            fprintf(stderr, "Ошибка ввода.\n");
        }
        stack_free(st);

        puts("\nХотите повторить работу? (1 - да, 0 - выход):");
        if (read_int_safe(&repeat) != 1)
        {
            repeat = 0;
        }
    } while (repeat == 1);

    puts("Программа успешно завершила работу.");
    return 0;
}

