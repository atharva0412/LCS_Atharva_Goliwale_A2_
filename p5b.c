//TASK-2: Find the longest repeating subsequence (LRS). Consider it as a variation of the longest common subsequence (LCS) problem.
//Let the given string be S. You need to find the LRS within S. To use the LCS framework, youeffectively compare S with itself. So, consider 
//string1 = S and string2 = S.

//Example: AABCBDC
//LRS= ABC or ABD

#include <stdio.h>
#include <string.h>

int max(int a, int b) { return (a > b) ? a : b; }

int main() {
    char s[100];
    printf("Enter string: ");
    scanf("%s", s);

    int n = strlen(s);
    int dp[101][101];

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 || j == 0)
                dp[i][j] = 0;
            else if (s[i-1] == s[j-1] && i != j)
                dp[i][j] = 1 + dp[i-1][j-1];
            else
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
        }
    }

    int len = dp[n][n];
    printf("Length of Longest Repeating Subsequence = %d\n", len);

    char lrs[101];
    lrs[len] = '\0';

    int i = n, j = n, index = len - 1;
    while (i > 0 && j > 0) {
        if (s[i-1] == s[j-1] && i != j) {
            lrs[index] = s[i-1];
            index--;
            i--;
            j--;
        } else if (dp[i-1][j] > dp[i][j-1]) {
            i--;
        } else {
            j--;
        }
    }

    printf("Longest Repeating Subsequence = %s\n", lrs);
    return 0;
}

