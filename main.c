#define _CRT_SECURE_NO_WARNINGS
#include "sort_lab.h"
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void clear_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}
static int read_int(const char* prompt, int lo, int hi) {
    int val, rc;

    for (;;) {
        printf("%s", prompt);
        rc = scanf("%d", &val);
        if (rc == EOF) {
            return lo;
        }
        clear_buffer();
        if (rc == 1 && val >= lo && val <= hi) {
            return val;
        }
        printf("Ошибка ввода: введите число от %d до %d.\n", lo, hi);
    }
}
static double benchmark_sort(sort_fn fn, const int* base, int n, int repeats) {
    int* work = (int*)malloc((size_t)n * sizeof(int));
    clock_t t, sum = 0;
    int r;
    if (work == NULL) {
        return -1.0;
    }
    for (r = 0; r < repeats; r++) {
        copy_array(base, work, n);
        t = clock();
        fn(work, n);
        sum += clock() - t;
    }
    free(work);
    return ((double)sum / repeats) / (double)CLOCKS_PER_SEC;
}
int main(void) {
    const int sizes[] = { 100, 1000, 10000 };
    const int num_sizes = 3;
    const int data_types[] = { DATA_RANDOM, DATA_PARTIAL, DATA_REVERSED, DATA_NEARLY };
    const char* type_names[] = {
        "Случайный", "Частично (75%)", "Обратный", "Почти отсорт."
    };
    const char* algo_names[] = { "Bubble", "Kokteil", "Select", "Insert" };
    const sort_fn algos[] = { sort_bubble, sort_kokteil, sort_select, sort_insert };
    int size, data_type, i, t_idx, a_idx;
    int* ptrarr = NULL;
    int* check_arr = NULL;
    clock_t t;
    double elapsed;
    system("chcp 1251 > nul");
    setlocale(LC_CTYPE, "RUS");
    srand(42u);

    /* Задание 2: одиночный замер с вводом размера и проверкой корректности */
    size = read_int("Введите размер массива для проверки sort_insert: ", MIN_SIZE, MAX_SIZE);
    data_type = read_int("Тип (1-случ., 2-част., 3-обр., 4-почти): ", DATA_RANDOM, DATA_NEARLY);
    ptrarr = (int*)malloc((size_t)size * sizeof(int));
    check_arr = (int*)malloc((size_t)size * sizeof(int));
    if (ptrarr == NULL || check_arr == NULL) {
        printf("Ошибка выделения памяти.\n");
        free(ptrarr);
        free(check_arr);
        return 1;
    }
    fill_array_by_type(ptrarr, size, data_type);
    if (size <= PRINT_LIMIT) {
        printf("Исходный массив: ");
        put_array(ptrarr, size);
    }
    copy_array(ptrarr, check_arr, size);
    t = clock();
    sort_insert(check_arr, size);
    elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    if (size <= PRINT_LIMIT) {
        printf("Отсортированный массив: ");
        put_array(check_arr, size);
    }
    printf("Время sort_insert (N=%d): %.6f с [%s]\n\n",
        size, elapsed, is_sorted(check_arr, size) ? "ОК" : "ОШИБКА");
    free(ptrarr);
    free(check_arr);

    /* Задание 3 (п. 1): сравнение простых сортировок на 100, 1000, 10000 */
    printf("%-16s | %-8s | %-10s | %-10s | %-10s | %-10s\n",
        "Тип массива", "Размер N", "Bubble", "Kokteil", "Select", "Insert");
    printf("-----------------+----------+------------+------------+------------+------------\n");
    for (i = 0; i < num_sizes; i++) {
        int n = sizes[i];
        int repeats = (n <= 1000) ? 20 : 3;
        int* base = (int*)malloc((size_t)n * sizeof(int));
        if (base == NULL) {
            printf("Ошибка выделения памяти для N=%d\n", n);
            return 1;
        }
        for (t_idx = 0; t_idx < 4; t_idx++) {
            double times[4];
            srand(1000u + (unsigned)n + (unsigned)t_idx);
            fill_array_by_type(base, n, data_types[t_idx]);
            for (a_idx = 0; a_idx < 4; a_idx++) {
                times[a_idx] = benchmark_sort(algos[a_idx], base, n, repeats);
            }
            printf("%-16s | %-8d | %-10.6f | %-10.6f | %-10.6f | %-10.6f\n",
                type_names[t_idx], n, times[0], times[1], times[2], times[3]);
        }
        free(base);
    }
    (void)algo_names;
    return 0;
}