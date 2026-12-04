/* Experiment 7: 0/1 Knapsack Problem — Greedy vs. Dynamic Programming Analysis */
#include <stdio.h>

#define MAX 50

typedef struct {
    int id;
    int weight;
    int value;
    double ratio;
} Item;

int maxInt(int a, int b) {
    return (a > b) ? a : b;
}

int greedyKnapsack01(Item items[], int n, int W) {
    Item sorted[MAX];
    for (int i = 0; i < n; i++) {
        sorted[i] = items[i];
        sorted[i].ratio = (double)items[i].value / items[i].weight;
    }

    /* Sort by value-to-weight ratio descending */
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (sorted[j].ratio < sorted[j + 1].ratio) {
                Item temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    int currentWeight = 0, totalValue = 0;
    printf("\n[Greedy by Value/Weight Ratio] Selected items: ");
    for (int i = 0; i < n; i++) {
        if (currentWeight + sorted[i].weight <= W) {
            currentWeight += sorted[i].weight;
            totalValue += sorted[i].value;
            printf("Item%d(w=%d,v=%d) ", sorted[i].id, sorted[i].weight, sorted[i].value);
        }
    }
    printf("\nGreedy Total Value: %d (Weight used: %d/%d)\n", totalValue, currentWeight, W);
    return totalValue;
}

int dpKnapsack01(Item items[], int n, int W) {
    int dp[MAX][MAX];

    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            if (i == 0 || w == 0) {
                dp[i][w] = 0;
            } else if (items[i - 1].weight <= w) {
                dp[i][w] = maxInt(
                    items[i - 1].value + dp[i - 1][w - items[i - 1].weight],
                    dp[i - 1][w]
                );
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    int res = dp[n][W];
    int w = W;
    printf("[Dynamic Programming] Optimal selected items: ");
    for (int i = n; i > 0 && res > 0; i--) {
        if (res != dp[i - 1][w]) {
            printf("Item%d(w=%d,v=%d) ", items[i - 1].id, items[i - 1].weight, items[i - 1].value);
            res -= items[i - 1].value;
            w -= items[i - 1].weight;
        }
    }
    printf("\nDP Optimal Total Value: %d\n", dp[n][W]);
    return dp[n][W];
}

int main() {
    int n, W;
    printf("Enter number of items: ");
    scanf("%d", &n);

    Item items[MAX];
    for (int i = 0; i < n; i++) {
        items[i].id = i + 1;
        printf("Enter weight and value for Item %d: ", i + 1);
        scanf("%d %d", &items[i].weight, &items[i].value);
    }

    printf("Enter knapsack capacity W: ");
    scanf("%d", &W);

    int gVal = greedyKnapsack01(items, n, W);
    int dVal = dpKnapsack01(items, n, W);

    printf("\nAnalysis: Greedy takes O(n log n) but can be suboptimal for 0/1 Knapsack (%d vs %d).\n", gVal, dVal);
    printf("DP guarantees optimality in O(n * W) time and space.\n");
    return 0;
}