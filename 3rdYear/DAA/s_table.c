#include <stdio.h>
#include <limits.h>

#define MAX 10

void printOptimalParens(int s[MAX][MAX], int i, int j) {
    if (i == j) {
        printf("A%d", i);
    } else {
        printf("(");
        printOptimalParens(s, i, s[i][j]);
        printOptimalParens(s, s[i][j] + 1, j);
        printf(")");
    }
}

int main() {
    int n, i, j, k, L, q;
    printf("Enter number of matrices: ");
    scanf("%d", &n);

    int p[MAX];
    int row, col;

    for (i = 1; i <= n; i++) {
        printf("Enter row and col size of A%d: ", i);
        scanf("%d %d", &row, &col);
        if (i == 1)
            p[0] = row;
        else if (p[i - 1] != row) {
            printf("Dimension mismatch between A%d and A%d!\n", i-1, i);
            return 1;
        }
        p[i] = col;
    }

    int m[MAX][MAX] = {0}, s[MAX][MAX] = {0};

    for (L = 2; L <= n; L++) { // L is chain length
        for (i = 1; i <= n - L + 1; i++) {
            j = i + L - 1;
            m[i][j] = INT_MAX;
            for (k = i; k < j; k++) {
                q = m[i][k] + m[k+1][j] + p[i-1] * p[k] * p[j];
                if (q < m[i][j]) {
                    m[i][j] = q;
                    s[i][j] = k;
                }
            }
        }
    }

    printf("\nM Table:\n");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) {
            if (i > j) printf("%4d ", 0);
            else       printf("%4d ", m[i][j]);
        }
        printf("\n");
    }

    printf("\nS Table:\n");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) {
            if (i > j) printf("%4d ", 0);
            else       printf("%4d ", s[i][j]);
        }
        printf("\n");
    }

    printf("\nOptimal parenthesization: ");
    printOptimalParens(s, 1, n);
    printf("\n");

    printf("The optimal ordering of the given matrices requires %d scalar multiplications.\n", m[1][n]);

    return 0;
}
