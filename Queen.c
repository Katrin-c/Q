#include <stdio.h>
#include <stdlib.h>
int K;
long long count = 0;
int Matrix[20][20];
int Mass[20];
int S[21], Q[21], R[41], L[41];
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}
int nextPermutation(int Mass[], int K)
{
    int i, j;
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
    int left = i + 1;
    int right = K - 1;
    while (left < right)
    {
        swap(&Mass[left], &Mass[right]);
        left++;
        right--;
    }
    return 1;
}
int checkDiagonal()
{
    int i, j;
    for (i = 0; i < K; i++)
    {
        for (j = i + 1; j < K; j++)
        {
            if (abs(Mass[i] - Mass[j]) == j - i)
            {
                return 0;
            }
        }
    }
    return 1;
}
void printMatrix()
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
void MatrixMethod()
{
    int i, j;
    count = 0;
    for (i = 0; i < K; i++)
    {
        Mass[i] = i + 1;
    }
    do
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
        if (checkDiagonal())
        {
            count++;
            printf("\nSolution %lld:\n", count);
            printMatrix();
        }
    } while (nextPermutation(Mass, K));
    printf("\nTotal number of solutions: %lld\n", count);
}
void Queen(int j)
{
    int i, k;
    for (i = 1; i <= K; i++)
    {
        if (S[i] == 0 && R[j - i + K - 1] == 0 && L[j + i] == 0)
        {
            S[i] = 1;
            R[j - i + K - 1] = 1;
            L[j + i] = 1;
            Q[j] = i;
            if (j == K)
            {
                count++;
                printf("\nSolution %lld: ", count);
                for (k = 1; k <= K; k++)
                {
                    printf("%d ", Q[k]);
                }
                printf("\n");
            }
            else
            {
                Queen(j + 1);
            }
            S[i] = 0;
            R[j - i + K - 1] = 0;
            L[j + i] = 0;
        }
    }
}
int main()
{
    int i, choice;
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
        MatrixMethod();
    }
    else if (choice == 2)
    {
        printf("\nKostyuk method:\n");
        count = 0;
        for (i = 0; i < 21; i++)
        {
            S[i] = 0;
            Q[i] = 0;
        }
        for (i = 0; i < 41; i++)
        {
            R[i] = 0;
            L[i] = 0;
        }
        Queen(1);
        printf("\nTotal number of solutions: %lld\n", count);
    }
    else
    {
        printf("Incorrect choice!\n");
    }
    return 0;
}
