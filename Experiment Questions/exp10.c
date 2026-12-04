/* Experiment 10: Rabin-Karp, Knuth-Morris-Pratt (KMP), and Naïve String-Matching Algorithms */
#include <stdio.h>
#include <string.h>

#define MAX_LEN 1000
#define D 256
#define Q 101

/* 1. Naive String Matching */
void naiveSearch(const char *text, const char *pat) {
    int n = (int)strlen(text);
    int m = (int)strlen(pat);
    int matches = 0;

    printf("[Naive] Matches at indices: ");
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && text[i + j] == pat[j]) {
            j++;
        }
        if (j == m) {
            printf("%d ", i);
            matches++;
        }
    }
    if (matches == 0) printf("None");
    printf("\n");
}

/* 2. Rabin-Karp Algorithm */
void rabinKarpSearch(const char *text, const char *pat) {
    int n = (int)strlen(text);
    int m = (int)strlen(pat);
    int pHash = 0;
    int tHash = 0;
    int h = 1;
    int matches = 0;

    for (int i = 0; i < m - 1; i++) {
        h = (h * D) % Q;
    }

    for (int i = 0; i < m; i++) {
        pHash = (D * pHash + (unsigned char)pat[i]) % Q;
        tHash = (D * tHash + (unsigned char)text[i]) % Q;
    }

    printf("[Rabin-Karp] Matches at indices: ");
    for (int i = 0; i <= n - m; i++) {
        if (pHash == tHash) {
            int j = 0;
            while (j < m && text[i + j] == pat[j]) {
                j++;
            }
            if (j == m) {
                printf("%d ", i);
                matches++;
            }
        }
        if (i < n - m) {
            tHash = (D * (tHash - (unsigned char)text[i] * h) + (unsigned char)text[i + m]) % Q;
            if (tHash < 0) {
                tHash += Q;
            }
        }
    }
    if (matches == 0) printf("None");
    printf("\n");
}

/* 3. KMP Algorithm */
void computeLPS(const char *pat, int m, int lps[]) {
    int len = 0;
    lps[0] = 0;
    int i = 1;

    while (i < m) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

void kmpSearch(const char *text, const char *pat) {
    int n = (int)strlen(text);
    int m = (int)strlen(pat);
    int lps[MAX_LEN];
    int matches = 0;

    computeLPS(pat, m, lps);

    int i = 0, j = 0;
    printf("[KMP] Matches at indices: ");
    while (i < n) {
        if (pat[j] == text[i]) {
            i++;
            j++;
        }
        if (j == m) {
            printf("%d ", i - j);
            matches++;
            j = lps[j - 1];
        } else if (i < n && pat[j] != text[i]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }
    if (matches == 0) printf("None");
    printf("\n");
}

int main() {
    char text[MAX_LEN], pat[MAX_LEN];

    printf("Enter text string: ");
    scanf("%999s", text);

    printf("Enter pattern string: ");
    scanf("%999s", pat);

    if (strlen(pat) == 0 || strlen(pat) > strlen(text)) {
        printf("Invalid pattern length.\n");
        return 1;
    }

    naiveSearch(text, pat);
    rabinKarpSearch(text, pat);
    kmpSearch(text, pat);

    return 0;
}