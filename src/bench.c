#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "stack.h"
#include "sort.h"
#include "io_utils.h"

int stacks_equal_and_sorted(Stack *a, Stack *b)
{
    if (stack_size(a) != stack_size(b)) return 0;
    int first = 1;
    int prev = 0;
    int va = 0;
    int vb = 0;

    while (stack_pop(a, &va) == STACK_OK && stack_pop(b, &vb) == STACK_OK)
    {
        if (va != vb) return 0;
        if (!first && va < prev) return 0;
        prev = va;
        first = 0;
    }
    return stack_is_empty(a) && stack_is_empty(b);
}

int main(void)
{
    const int sizes[] = {100, 200, 400, 800, 1600, 3200, 6400, 12800, 25600, 51200, 102400};
    int count = (int)(sizeof(sizes) / sizeof(sizes[0]));

    FILE *csv = fopen("results.csv", "w");
    if (csv == NULL)
    {
        fprintf(stderr, "Ошибка: не удалось создать results.csv\n");
        return 1;
    }
    fprintf(csv, "n,insertion_ms,merge_ms\n");

    puts("Замер скорости сортировок (стек на связном списке):");
    printf("%-8s | %-18s | %-18s | %-10s\n", "n", "Включение (мс)", "Слияние (мс)", "Проверка");
    puts("------------------------------------------------------------------------------");

    for (int i = 0; i < count; i++)
    {
        int n = sizes[i];
        char path[64];
        snprintf(path, sizeof(path), "tests/test_%d.txt", n);

        int runs;
        if (n <= 200) runs = 50;
        else if (n <= 800) runs = 20;
        else if (n <= 3200) runs = 10;
        else if (n <= 12800) runs = 3;
        else runs = 1;

        double total_ins = 0.0;
        double total_mrg = 0.0;
        int ok = 1;

        for (int r = 0; r < runs; r++)
        {
            Stack *s1 = stack_create();
            Stack *s2 = stack_create();
            if (s1 == NULL || s2 == NULL ||
                !load_stack_from_file(path, s1) ||
                !load_stack_from_file(path, s2))
            {
                fprintf(stderr, "Ошибка чтения файла %s\n", path);
                stack_free(s1);
                stack_free(s2);
                fclose(csv);
                return 1;
            }

            clock_t t1 = clock();
            StackStatus st1 = insertion_sort_stack(s1);
            clock_t t2 = clock();

            clock_t t3 = clock();
            StackStatus st2 = merge_sort_stack(s2);
            clock_t t4 = clock();

            total_ins += (double)(t2 - t1) * 1000.0 / (double)CLOCKS_PER_SEC;
            total_mrg += (double)(t4 - t3) * 1000.0 / (double)CLOCKS_PER_SEC;

            if (st1 != STACK_OK || st2 != STACK_OK || !stacks_equal_and_sorted(s1, s2))
            {
                ok = 0;
            }

            stack_free(s1);
            stack_free(s2);
        }

        double avg_ins = total_ins / runs;
        double avg_mrg = total_mrg / runs;

        printf("%-8d | %-18.3f | %-18.3f | %s\n", n, avg_ins, avg_mrg, ok ? "OK" : "FAIL");
        fprintf(csv, "%d,%.3f,%.3f\n", n, avg_ins, avg_mrg);

        if (!ok)
        {
            fprintf(stderr, "Ошибка: результаты сортировок не совпали для n = %d!\n", n);
            fclose(csv);
            return 1;
        }
    }

    fclose(csv);
    puts("Результаты сохранены в results.csv");
    return 0;
}


