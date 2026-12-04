/* Experiment 9: 0/1 Knapsack — Backtracking, Branch-and-Bound, and Dynamic Programming Comparison */
#include <stdio.h>
#include <stdlib.h>

#define MAX 30

typedef struct {
    int weight;
    int value;
    double ratio;
} Item;

int maxInt(int a, int b) {
    return (a > b) ? a : b;
}

/* 1. Dynamic Programming */
int knapsackDP(Item items[], int n, int W) {
    int dp[MAX][MAX];
    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (items[i - 1].weight <= w)
                dp[i][w] = maxInt(items[i - 1].value + dp[i - 1][w - items[i - 1].weight], dp[i - 1][w]);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }
    return dp[n][W];
}

/* 2. Backtracking */
void knapsackBacktrackUtil(Item items[], int n, int W, int idx, int curW, int curV, int *bestV, long long *nodes) {
    (*nodes)++;
    if (curW <= W && curV > *bestV) {
        *bestV = curV;
    }
    if (idx == n || curW >= W) {
        return;
    }

    /* Include item[idx] */
    if (curW + items[idx].weight <= W) {
        knapsackBacktrackUtil(items, n, W, idx + 1, curW + items[idx].weight, curV + items[idx].value, bestV, nodes);
    }

    /* Exclude item[idx] */
    knapsackBacktrackUtil(items, n, W, idx + 1, curW, curV, bestV, nodes);
}

int knapsackBacktrack(Item items[], int n, int W, long long *nodes) {
    int bestV = 0;
    *nodes = 0;
    knapsackBacktrackUtil(items, n, W, 0, 0, 0, &bestV, nodes);
    return bestV;
}

/* 3. Branch and Bound (Fractional upper bound) */
double upperBound(Item sorted[], int n, int W, int idx, int curW, int curV) {
    if (curW >= W) return 0.0;
    double bound = (double)curV;
    int totalW = curW;
    int i = idx;

    while (i < n && totalW + sorted[i].weight <= W) {
        totalW += sorted[i].weight;
        bound += sorted[i].value;
        i++;
    }
    if (i < n) {
        bound += (double)(W - totalW) * sorted[i].ratio;
    }
    return bound;
}

void knapsackBranchBoundUtil(Item sorted[], int n, int W, int idx, int curW, int curV, int *bestV, long long *nodes) {
    (*nodes)++;
    if (curW <= W && curV > *bestV) {
        *bestV = curV;
    }
    if (idx == n) {
        return;
    }

    double ub = upperBound(sorted, n, W, idx, curW, curV);
    if (ub <= *bestV) {
        return; /* Prune branch */
    }

    if (curW + sorted[idx].weight <= W) {
        knapsackBranchBoundUtil(sorted, n, W, idx + 1, curW + sorted[idx].weight, curV + sorted[idx].value, bestV, nodes);
    }
    knapsackBranchBoundUtil(sorted, n, W, idx + 1, curW, curV, bestV, nodes);
}

int knapsackBranchBound(Item items[], int n, int W, long long *nodes) {
    Item sorted[MAX];
    for (int i = 0; i < n; i++) {
        sorted[i] = items[i];
        sorted[i].ratio = (double)items[i].value / items[i].weight;
    }
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (sorted[j].ratio < sorted[j + 1].ratio) {
                Item tmp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = tmp;
            }
        }
    }

    int bestV = 0;
    *nodes = 0;
    knapsackBranchBoundUtil(sorted, n, W, 0, 0, 0, &bestV, nodes);
    return bestV;
}

int main() {
    int n, W;
    printf("Enter number of items: ");
    scanf("%d", &n);

    Item items[MAX];
    for (int i = 0; i < n; i++) {
        printf("Enter weight and value for Item %d: ", i + 1);
        scanf("%d %d", &items[i].weight, &items[i].value);
    }

    printf("Enter knapsack capacity W: ");
    scanf("%d", &W);

    long long btNodes = 0, bbNodes = 0;
    int dpAns = knapsackDP(items, n, W);
    int btAns = knapsackBacktrack(items, n, W, &btNodes);
    int bbAns = knapsackBranchBound(items, n, W, &bbNodes);

    printf("\n--- Comparison Results ---\n");
    printf("Dynamic Programming : Max Value = %d | Time O(n*W)\n", dpAns);
    printf("Backtracking        : Max Value = %d | Nodes explored = %lld\n", btAns, btNodes);
    printf("Branch and Bound    : Max Value = %d | Nodes explored = %lld\n", bbAns, bbNodes);

    return 0;
}