#include <stdio.h>
#include <stdlib.h>
int isSafe(int **board, int row, int col, int K) {
    for (int i = 0; i < row; i++)
        if (board[i][col]) return 0;
    for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--)
        if (board[i][j]) return 0;
    for (int i = row - 1, j = col + 1; i >= 0 && j < K; i--, j++)
        if (board[i][j]) return 0;
    return 1;
}
void backtrackMatrix(int **board, int row, int K, int *count) {
    if (row == K) {
        (*count)++;
        return;
    }
    for (int col = 0; col < K; col++) {
        if (isSafe(board, row, col, K)) {
            board[row][col] = 1;
            backtrackMatrix(board, row + 1, K, count);
            board[row][col] = 0;
        }
    }
}
int solveQueensMatrix(int K) {
    int count = 0;
    int **board = (int **)malloc(K * sizeof(int *));
    for (int i = 0; i < K; i++)
        board[i] = (int *)calloc(K, sizeof(int));
    backtrackMatrix(board, 0, K, &count);
    for (int i = 0; i < K; i++) free(board[i]);
    free(board);
    return count;
}
void tryQueenKostyuk(int i, int K, int *a, int *b, int *c, int *count) {
    for (int j = 0; j < K; j++) {
        if (a[j] && b[i + j] && c[i - j + K - 1]) {
            a[j] = b[i + j] = c[i - j + K - 1] = 0;
            if (i < K - 1) tryQueenKostyuk(i + 1, K, a, b, c, count);
            else (*count)++;

            a[j] = b[i + j] = c[i - j + K - 1] = 1;
        }
    }
}
int solveQueensKostyuk(int K) {
    int count = 0;
    int *a = (int *)malloc(K * sizeof(int));
    int *b = (int *)malloc((2 * K - 1) * sizeof(int));
    int *c = (int *)malloc((2 * K - 1) * sizeof(int));
    for (int i = 0; i < K; i++) a[i] = 1;
    for (int i = 0; i < 2 * K - 1; i++) b[i] = c[i] = 1;
    tryQueenKostyuk(0, K, a, b, c, &count);
    free(a);
    free(b);
    free(c);
    return count;
}
int main() {
    int K;
    printf("Enter number of queens K: ");
    if (scanf("%d", &K) != 1 || K <= 0) {
        printf("Input error.\n");
        return 1;
    }
    printf("1. Brute-force method (matrix): %d\n", solveQueensMatrix(K));
    printf("2. Kostyuk's algorithm: %d\n", solveQueensKostyuk(K));
    return 0;
}