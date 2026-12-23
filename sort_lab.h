#ifndef SORT_LAB_H
#define SORT_LAB_H

#include <stddef.h>

#define MIN_SIZE 1
#define MAX_SIZE 100000
#define PRINT_LIMIT 30

#define RAND_MIN -1000
#define RAND_MAX_VAL 1000

#define DATA_RANDOM 1
#define DATA_PARTIAL 2
#define DATA_REVERSED 3
#define DATA_NEARLY 4

typedef void (*sort_fn)(int*, int);

void sort_bubble(int* ptrarr, int n);
void sort_kokteil(int* ptrarr, int n);
void sort_select(int* ptrarr, int n);
void sort_insert(int* ptrarr, int n);

int* full_array(int* ptrarr, int n);
int put_array(const int* ptrarr, int n);

int* fill_array_by_type(int* ptrarr, int n, int data_type);
void copy_array(const int* src, int* dst, int n);
int is_sorted(const int* ptrarr, int n);

#endif