#include <stdio.h>

int main() {
    for (int i = 1; i <= 3; i++) {
        for (int j = 1; j <= 9; j++) {
            if (j == 1 || j == 5 || j == 9)
                printf("*");
            else
                printf(" ");
        }
        printf("\n");
    }

    return 0;
}