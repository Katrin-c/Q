#include <stdio.h>
#include <stdlib.h>
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}
int nextPermutation(int Mass[], int K)
{
    int i, j;
    int left, right;
    i = K - 2;
    while (i >= 0 && Mass[i] >= Mass[i + 1])
    {
        i--;
    }
    if (i < 0)
    {
        return 0;
    }
    j = K - 1;
    while (Mass[j] <= Mass[i])
    {
        j--;
    }
    swap(&Mass[i], &Mass[j]);
    left = i + 1;
    right = K - 1;
    while (left < right)
    {
        swap(&Mass[left], &Mass[right]);
        left++;
        right--;
    }
    return 1;
}
int checkDiagonal(int Mass[], int K)
{
    int i, j;
    for (i = 0; i < K; i++)
    {
        for (j = i + 1; j < K; j++)
        {
            if (Mass[i] - Mass[j] == j - i ||
                Mass[j] - Mass[i] == j - i)
            {
                return 0;
            }
        }
    }
    return 1;
}
void printMatrix(int **Matrix, int K)
{
    int i, j;
    for (i = 0; i < K; i++)
    {
        for (j = 0; j < K; j++)
        {
            printf("%d ", Matrix[i][j]);
        }
        printf("\n");
    }
}
void MatrixMethod(int K)
{
    int i, j;
    int hasNext = 1;
    long long count = 0;
    int *Mass;
    int **Matrix;
    Mass = (int*)malloc(K * sizeof(int));
    Matrix = (int**)malloc(K * sizeof(int*));
    if (Mass == NULL || Matrix == NULL)
    {
        printf("Memory allocation error!\n");
        free(Mass);
        free(Matrix);
        return;
    }
    for (i = 0; i < K; i++)
    {
        Matrix[i] = (int*)malloc(K * sizeof(int));
        if (Matrix[i] == NULL)
        {
            printf("Memory allocation error!\n");

            for (j = 0; j < i; j++)
            {
                free(Matrix[j]);
            }
            free(Matrix);
            free(Mass);
            return;
        }
    }
    for (i = 0; i < K; i++)
    {
        Mass[i] = i + 1;
    }
    while (hasNext)
    {
        for (i = 0; i < K; i++)
        {
            for (j = 0; j < K; j++)
            {
                Matrix[i][j] = 0;
            }
        }
        for (i = 0; i < K; i++)
        {
            Matrix[i][Mass[i] - 1] = 1;
        }
        if (checkDiagonal(Mass, K))
        {
            count++;
            printf("\nSolution %lld:\n", count);
            printMatrix(Matrix, K);
        }
        hasNext = nextPermutation(Mass, K);
    }
    printf("\nTotal number of solutions: %lld\n", count);
    for (i = 0; i < K; i++)
    {
        free(Matrix[i]);
    }
    free(Matrix);
    free(Mass);
}
void Queen(int K, int j, int S[], int Q[],
           int R[], int L[], long long *count)
{
    int i, k;
    for (i = 1; i <= K; i++)
    {
        if (S[i] == 0 &&
            R[j - i + K - 1] == 0 &&
            L[j + i] == 0)
        {
            S[i] = 1;
            R[j - i + K - 1] = 1;
            L[j + i] = 1;
            Q[j] = i;
            if (j == K)
            {
                (*count)++;
                printf("\nSolution %lld: ", *count);
                for (k = 1; k <= K; k++)
                {
                    printf("%d ", Q[k]);
                }
                printf("\n");
            }
            else
            {
                Queen(K, j + 1, S, Q, R, L, count);
            }
            S[i] = 0;
            R[j - i + K - 1] = 0;
            L[j + i] = 0;
        }
    }
}
void KostyukMethod(int K)
{
    int i;
    long long count = 0;
    int *S;
    int *Q;
    int *R;
    int *L;
    S = (int*)malloc((K + 1) * sizeof(int));
    Q = (int*)malloc((K + 1) * sizeof(int));
    R = (int*)malloc((2 * K + 1) * sizeof(int));
    L = (int*)malloc((2 * K + 1) * sizeof(int));
    if (S == NULL || Q == NULL || R == NULL || L == NULL)
    {
        printf("Memory allocation error!\n");
        free(S);
        free(Q);
        free(R);
        free(L);
        return;
    }
    for (i = 0; i <= K; i++)
    {
        S[i] = 0;
        Q[i] = 0;
    }
    for (i = 0; i <= 2 * K; i++)
    {
        R[i] = 0;
        L[i] = 0;
    }
    Queen(K, 1, S, Q, R, L, &count);
    printf("\nTotal number of solutions: %lld\n", count);
    free(S);
    free(Q);
    free(R);
    free(L);
}
int main()
{
    int K, choice;
    printf("Enter the number of queens (K): ");
    if (scanf("%d", &K) != 1 || K < 1 || K > 20)
    {
        printf("Incorrect value of K!\n");
        return 0;
    }
    printf("\nChoose method:\n");
    printf("1 - Matrix method\n");
    printf("2 - Kostyuk method\n");
    printf("Your choice: ");
    if (scanf("%d", &choice) != 1)
    {
        printf("Incorrect choice!\n");
        return 0;
    }
    if (choice == 1)
    {
        printf("\nMatrix method:\n");
        MatrixMethod(K);
    }
    else if (choice == 2)
    {
        printf("\nKostyuk method:\n");
        KostyukMethod(K);
    }
    else
    {
        printf("Incorrect choice!\n");
    }
    return 0;
}
