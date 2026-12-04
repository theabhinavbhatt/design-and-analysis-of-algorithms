/*
 * Experiment 4: Activity Selection Problem (Greedy Approach)
 * Question: Write a C program to implement the Activity Selection problem using
 *           the Greedy Choice property (earliest finish time) and analyze its scalability.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double now_ms(void) {
    return (double)clock() * 1000.0 / CLOCKS_PER_SEC;
}

typedef struct {
    int id;
    int start;
    int finish;
} Activity;

int cmp_finish(const void *a, const void *b) {
    const Activity *x = (const Activity*)a;
    const Activity *y = (const Activity*)b;
    return (x->finish > y->finish) - (x->finish < y->finish);
}

/* ---------------- GREEDY ACTIVITY SELECTION ---------------- */
int activity_selection(Activity acts[], int n, Activity selected[]) {
    if (n <= 0) return 0;
    qsort(acts, n, sizeof(Activity), cmp_finish);

    int count = 0;
    selected[count++] = acts[0];
    int last_finish = acts[0].finish;

    for (int i = 1; i < n; i++) {
        if (acts[i].start >= last_finish) {
            selected[count++] = acts[i];
            last_finish = acts[i].finish;
        }
    }
    return count;
}

int main(void) {
    Activity sample[] = {
        {1, 1, 3}, {2, 2, 5}, {3, 3, 6}, {4, 5, 7},
        {5, 6, 8}, {6, 7, 10}, {7, 8, 11}
    };
    Activity chosen[7];
    int k = activity_selection(sample, 7, chosen);

    printf("--- Sample Schedule Output ---\n");
    printf("Total Activities Given : 7\n");
    printf("Max Compatible Count   : %d\n", k);
    printf("Selected Activities    : ");
    for (int i = 0; i < k; i++)
        printf("A%d[%d,%d)%s", chosen[i].id, chosen[i].start, chosen[i].finish,
               (i + 1 < k) ? ", " : "\n\n");

    int sizes[] = {1000, 5000, 10000, 25000, 50000, 100000};
    srand(42);
    printf("%-16s | %-16s | %-20s\n",
           "Activities (N)", "Selected Count", "Execution Time (ms)");
    printf("----------------------------------------------------------\n");

    for (int s = 0; s < 6; s++) {
        int n = sizes[s];
        Activity *arr = (Activity*)malloc(n * sizeof(Activity));
        Activity *res = (Activity*)malloc(n * sizeof(Activity));
        for (int i = 0; i < n; i++) {
            arr[i].id = i + 1;
            arr[i].start = rand() % (n * 2);
            arr[i].finish = arr[i].start + (rand() % 20 + 1);
        }
        double t0 = now_ms();
        int cnt = activity_selection(arr, n, res);
        double ms = now_ms() - t0;
        printf("%-16d | %-16d | %-20.4f\n", n, cnt, ms);
        free(arr); free(res);
    }
    return 0;
}