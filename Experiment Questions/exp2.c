/*
 * Experiment 2: Merge Sort and Quick Sort Performance Comparison
 * Question: Write a C program to implement divide-and-conquer-based Merge Sort and
 *           Quick Sort algorithms and compare their performance for the same set of elements.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static double now_ms(void) {
    return (double)clock() * 1000.0 / CLOCKS_PER_SEC;
}

/* ---------------- MERGE SORT ---------------- */
void merge(int arr[], int tmp[], int left, int mid, int right) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right)
        tmp[k++] = (arr[i] <= arr[j]) ? arr[i++] : arr[j++];
    while (i <= mid) tmp[k++] = arr[i++];
    while (j <= right) tmp[k++] = arr[j++];
    for (i = left; i <= right; i++) arr[i] = tmp[i];
}

void merge_sort(int arr[], int tmp[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(arr, tmp, left, mid);
        merge_sort(arr, tmp, mid + 1, right);
        merge(arr, tmp, left, mid, right);
    }
}

/* ---------------- QUICK SORT (RANDOMIZED PIVOT) ---------------- */
void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }

int partition(int arr[], int low, int high) {
    int r = low + rand() % (high - low + 1);
    swap(&arr[r], &arr[high]);
    int pivot = arr[high], i = low - 1;
    for (int j = low; j < high; j++)
        if (arr[j] <= pivot) swap(&arr[++i], &arr[j]);
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quick_sort(arr, low, p - 1);
        quick_sort(arr, p + 1, high);
    }
}

/* ---------------- PERFORMANCE COMPARISON ---------------- */
int main(void) {
    int sizes[] = {1000, 5000, 10000, 25000, 50000, 100000};
    srand(42);

    printf("%-14s | %-18s | %-18s\n",
           "Elements (N)", "Merge Sort (ms)", "Quick Sort (ms)");
    printf("--------------------------------------------------------\n");

    for (int s = 0; s < 6; s++) {
        int n = sizes[s];
        int *base = (int*)malloc(n * sizeof(int));
        int *a_merge = (int*)malloc(n * sizeof(int));
        int *a_quick = (int*)malloc(n * sizeof(int));
        int *tmp = (int*)malloc(n * sizeof(int));

        for (int i = 0; i < n; i++) base[i] = rand() % 1000000;
        memcpy(a_merge, base, n * sizeof(int));
        memcpy(a_quick, base, n * sizeof(int));

        double t0 = now_ms();
        merge_sort(a_merge, tmp, 0, n - 1);
        double time_merge = now_ms() - t0;

        double t1 = now_ms();
        quick_sort(a_quick, 0, n - 1);
        double time_quick = now_ms() - t1;

        printf("%-14d | %-18.4f | %-18.4f\n", n, time_merge, time_quick);
        free(base); free(a_merge); free(a_quick); free(tmp);
    }
    return 0;
}