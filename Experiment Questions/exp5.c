/* Experiment 5: Matrix Chain Multiplication (Dynamic Programming Approach) */
#include <stdio.h>
#include <limits.h>

#define MAX 50

void printParenthesis(int i, int j, int bracket[MAX][MAX], char *name) {
    if (i == j) {
        printf("%c", (*name)++);
        return;
    }
    printf("(");
    printParenthesis(i, bracket[i][j], bracket, name);
    printParenthesis(bracket[i][j] + 1, j, bracket, name);
    printf(")");
}

int matrixChainOrder(int p[], int n) {
    int m[MAX][MAX];
    int bracket[MAX][MAX];

    for (int i = 1; i < n; i++) {
        m[i][i] = 0;
    }

    for (int len = 2; len < n; len++) {
        for (int i = 1; i <= n - len; i++) {
            int j = i + len - 1;
            m[i][j] = INT_MAX;
            for (int k = i; k < j; k++) {
                long long cost = (long long)m[i][k] + m[k + 1][j] +
                                 (long long)p[i - 1] * p[k] * p[j];
                if (cost < m[i][j]) {
                    m[i][j] = (int)cost;
                    bracket[i][j] = k;
                }
            }
        }
    }

    char name = 'A';
    printf("\nOptimal Parenthesization: ");
    printParenthesis(1, n - 1, bracket, &name);
    printf("\n");

    return m[1][n - 1];
}

int main() {
    int n;
    printf("Enter number of matrices: ");
    scanf("%d", &n);

    int p[MAX];
    printf("Enter %d dimensions (p0 p1 ... pn): ", n + 1);
    for (int i = 0; i <= n; i++) {
        scanf("%d", &p[i]);
    }

    int minOps = matrixChainOrder(p, n + 1);
    printf("Minimum number of scalar multiplications: %d\n", minOps);
    return 0;
}