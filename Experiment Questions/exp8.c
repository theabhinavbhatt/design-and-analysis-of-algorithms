/* Experiment 8: Sum of Subsets and n-Queens Problem (Backtracking Approach) */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 20

/* --- Part A: Sum of Subsets --- */
void sumOfSubsetsUtil(int set[], int subset[], int n, int idx, int currentSum, int target, int *foundCount) {
    if (currentSum == target) {
        (*foundCount)++;
        printf("  Subset %d: { ", *foundCount);
        for (int i = 0; i < idx; i++) {
            printf("%d ", subset[i]);
        }
        printf("}\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        if (currentSum + set[i] <= target) {
            bool alreadyUsedBefore = false;
            for (int k = 0; k < idx; k++) {
                if (subset[k] == set[i] && i == 0) {
                    alreadyUsedBefore = true;
                }
            }
            (void)alreadyUsedBefore;
        }
    }
}

/* Standard distinct-element subset backtracking */
void findSubsets(int set[], int subset[], int n, int pos, int subIdx, int currentSum, int target, int *count) {
    if (currentSum == target) {
        (*count)++;
        printf("  Subset %d: { ", *count);
        for (int i = 0; i < subIdx; i++) {
            printf("%d ", subset[i]);
        }
        printf("}\n");
        return;
    }

    for (int i = pos; i < n; i++) {
        if (currentSum + set[i] <= target) {
            subset[subIdx] = set[i];
            findSubsets(set, subset, n, i + 1, subIdx + 1, currentSum + set[i], target, count);
        }
    }
}

/* --- Part B: n-Queens Problem --- */
bool isSafe(int board[MAX][MAX], int row, int col, int N) {
    for (int i = 0; i < row; i++) {
        if (board[i][col]) return false;
    }
    for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j]) return false;
    }
    for (int i = row - 1, j = col + 1; i >= 0 && j < N; i--, j++) {
        if (board[i][j]) return false;
    }
    return true;
}

void solveNQueensUtil(int board[MAX][MAX], int row, int N, int *solCount) {
    if (row == N) {
        (*solCount)++;
        printf("  Solution %d:\n", *solCount);
        for (int i = 0; i < N; i++) {
            printf("    ");
            for (int j = 0; j < N; j++) {
                printf("%c ", board[i][j] ? 'Q' : '.');
            }
            printf("\n");
        }
        return;
    }

    for (int col = 0; col < N; col++) {
        if (isSafe(board, row, col, N)) {
            board[row][col] = 1;
            solveNQueensUtil(board, row + 1, N, solCount);
            board[row][col] = 0; /* Backtrack */
        }
    }
}

int main() {
    int n, target;
    printf("--- Sum of Subsets ---\n");
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int set[MAX], subset[MAX];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &set[i]);
    }
    printf("Enter target sum: ");
    scanf("%d", &target);

    int subCount = 0;
    printf("Subsets summing to %d:\n", target);
    findSubsets(set, subset, n, 0, 0, 0, target, &subCount);
    if (subCount == 0) printf("  No subset found.\n");

    int N;
    printf("\n--- n-Queens Problem ---\n");
    printf("Enter board size N: ");
    scanf("%d", &N);

    int board[MAX][MAX] = {0};
    int solCount = 0;
    solveNQueensUtil(board, 0, N, &solCount);
    printf("Total solutions for %d-Queens: %d\n", N, solCount);

    return 0;
}