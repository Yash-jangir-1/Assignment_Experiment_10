
#include <stdio.h>
#include <limits.h>
// Function to print optimal parenthesization
void printParenthesis(int i, int j, int n, int bracket[][n], char *name) {
if (i == j) {
printf("%c", (*name)++);
return;
}
printf("(");
printParenthesis(i, bracket[i][j], n, bracket, name);
printParenthesis(bracket[i][j] + 1, j, n, bracket, name);
printf(")");
}
// Function for Matrix Chain Multiplication using Dynamic Programming
void matrixChainOrder(int p[], int n) {
int m[n][n]; // Minimum multiplications
int bracket[n][n]; // To store k for optimal split
// Cost is zero when multiplying one matrix
for (int i = 1; i < n; i++)
m[i][i] = 0;
// L is chain length
for (int L = 2; L < n; L++) {
for (int i = 1; i < n - L + 1; i++) {
int j = i + L - 1;
m[i][j] = INT_MAX;
for (int k = i; k < j; k++) {
int q = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];
if (q < m[i][j]) {
m[i][j] = q;
bracket[i][j] = k;
}
}
}
}
printf("\nMinimum number of multiplications: %d\n", m[1][n - 1]);
printf("Optimal Parenthesization: ");
char name = 'A';
printParenthesis(1, n - 1, n, bracket, &name);
printf("\n");
}
int main() {
int n;
printf("Enter number of matrices: ");
scanf("%d", &n);
int p[n + 1];
printf("Enter dimensions array (P0 to Pn): ");
for (int i = 0; i <= n; i++) {
scanf("%d", &p[i]);
}
matrixChainOrder(p, n + 1);
return 0;
}