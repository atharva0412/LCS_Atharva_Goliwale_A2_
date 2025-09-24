//Aim: Implement Longest Common Subsequence (LCS) algorithm to find the length and LCS for DNA sequences.

//Problem Statement:
//DNA sequences can be viewed as strings of A, C, G, and T characters, which represent nucleotides. Finding the similarities between two DNA sequences
//are an important computation performed in bioinformatics.[Note that a subsequence might not include consecutive elements of the original sequence.]

//TASK-1: Find the similarity between the given X and Y sequence.

//X = AGCCCTAAGGGCTACCTAGCTT
//Y = GACAGCCTACAAGCGTTAGCTTG

#include <stdio.h>

#define MAX 100

void printMatrix(int dp[MAX][MAX], char dir[MAX][MAX], int m, int n, const char *X, const char *Y) {
    printf("\nLCS Matrix with directions:\n\n    ");
    for (int j = 0; j <= n; j++) {
        if (j == 0) printf("   ");
        else printf(" %c ", Y[j - 1]);
    }
    printf("\n");

    for (int i = 0; i <= m; i++) {
        if (i == 0) printf("  ");
        else printf("%c ", X[i - 1]);

        for (int j = 0; j <= n; j++) {
            printf("%2d", dp[i][j]);
            if (i > 0 && j > 0) {
                printf("%c ", dir[i][j]);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int LCS(const char *X, const char *Y, int m, int n) {
    int dp[MAX][MAX] = {0};
    char dir[MAX][MAX] = {0};

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
                dir[i][j] = 'd';
            } else if (dp[i - 1][j] >= dp[i][j - 1]) {
                dp[i][j] = dp[i - 1][j];
                dir[i][j] = 'u';
            } else {
                dp[i][j] = dp[i][j - 1];
                dir[i][j] = 'l';
            }
        }
    }

    printMatrix(dp, dir, m, n, X, Y);

    int i = m, j = n;
    char lcs[MAX];
    int index = 0;

    while (i > 0 && j > 0) {
        if (X[i - 1] == Y[j - 1]) {
            lcs[index++] = X[i - 1];
            i--; j--;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }

    printf("\nLength of LCS: %d\n", dp[m][n]);
    printf("LCS: ");
    for (int k = index - 1; k >= 0; k--) {
        printf("%c", lcs[k]);
    }
    printf("\n");

    return dp[m][n];
}

int main() {
    const char X[] = "AGCCCTAAGGGCTACCTAGCTT";
    const char Y[] = "GACAGCCTACAAGCGTTAGCTTG";

    int m = 0, n = 0;
    while (X[m] != '\0') m++;
    while (Y[n] != '\0') n++;

    LCS(X, Y, m, n);

    return 0;
}