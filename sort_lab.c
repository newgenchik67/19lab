#define _CRT_SECURE_NO_WARNINGS
#include "sort_lab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void swap_int(int* a, int* b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}
static int rand_range(int lo, int hi) {
    return lo + (rand() % (hi - lo + 1));
}
void sort_bubble(int* ptrarr, int n) {
    int i, j, swapped;
    if (ptrarr == NULL || n <= 1) {
        return;
    }
    for (i = 0; i < n - 1; i++) {
        swapped = 0;
        for (j = 0; j < n - 1 - i; j++) {
            if (ptrarr[j] > ptrarr[j + 1]) {
                swap_int(&ptrarr[j], &ptrarr[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}
void sort_kokteil(int* ptrarr, int n) {
    int left = 0;
    int right;
    int i, swapped;
    if (ptrarr == NULL || n <= 1) {
        return;
    }
    right = n - 1;
    while (left < right) {
        swapped = 0;
        for (i = left; i < right; i++) {
            if (ptrarr[i] > ptrarr[i + 1]) {
                swap_int(&ptrarr[i], &ptrarr[i + 1]);
                swapped = 1;
            }
        }
        right--;
        if (!swapped) {
            break;
        }
        swapped = 0;
        for (i = right; i > left; i--) {
            if (ptrarr[i - 1] > ptrarr[i]) {
                swap_int(&ptrarr[i - 1], &ptrarr[i]);
                swapped = 1;
            }
        }
        left++;
        if (!swapped) {
            break;
        }
    }
}
void sort_select(int* ptrarr, int n) {
    int i, j, min_idx;
    if (ptrarr == NULL || n <= 1) {
        return;
    }
    for (i = 0; i < n - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (ptrarr[j] < ptrarr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            swap_int(&ptrarr[i], &ptrarr[min_idx]);
        }
    }
}
void sort_insert(int* ptrarr, int n) {
    int i, j, key;
    if (ptrarr == NULL || n <= 1) {
        return;
    }
    for (i = 1; i < n; i++) {
        key = ptrarr[i];
        j = i - 1;
        while (j >= 0 && ptrarr[j] > key) {
            ptrarr[j + 1] = ptrarr[j];
            j--;
        }
        ptrarr[j + 1] = key;
    }
}
int* full_array(int* ptrarr, int n) {
    int i;
    if (ptrarr == NULL || n <= 0) {
        return NULL;
    }
    for (i = 0; i < n; i++) {
        ptrarr[i] = rand_range(RAND_MIN, RAND_MAX_VAL);
    }
    return ptrarr;
}
int put_array(const int* ptrarr, int n) {
    int i;
    if (ptrarr == NULL || n <= 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (i > 0) {
            putchar(' ');
        }
        printf("%d", ptrarr[i]);
    }
    putchar('\n');
    return n;
}
int* fill_array_by_type(int* ptrarr, int n, int data_type) {
    int i, a, b, swaps;
    if (ptrarr == NULL || n <= 0) {
        return NULL;
    }
    if (data_type == DATA_RANDOM) {
        return full_array(ptrarr, n);
    }
    if (data_type == DATA_REVERSED) {
        for (i = 0; i < n; i++) {
            ptrarr[i] = n - i;
        }
        return ptrarr;
    }
    for (i = 0; i < n; i++) {
        ptrarr[i] = i + 1;
    }
    if (data_type == DATA_PARTIAL) {
        swaps = (n * 25) / 100;
        for (i = 0; i < swaps; i++) {
            a = rand() % n;
            b = rand() % n;
            swap_int(&ptrarr[a], &ptrarr[b]);
        }
        return ptrarr;
    }
    if (data_type == DATA_NEARLY) {
        for (i = 0; i < n; i++) {
            b = i + rand_range(-5, 5);
            if (b < 0) {
                b = 0;
            }
            else if (b >= n) {
                b = n - 1;
            }
            swap_int(&ptrarr[i], &ptrarr[b]);
        }
        return ptrarr;
    }
    return full_array(ptrarr, n);
}
void copy_array(const int* src, int* dst, int n) {
    if (src == NULL || dst == NULL || n <= 0) {
        return;
    }
    memcpy(dst, src, (size_t)n * sizeof(int));
}
int is_sorted(const int* ptrarr, int n) {
    int i;
    if (ptrarr == NULL || n < 0) {
        return 0;
    }
    for (i = 1; i < n; i++) {
        if (ptrarr[i - 1] > ptrarr[i]) {
            return 0;
        }
    }
    return 1;
}