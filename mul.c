#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, block_k;
    int a, sum0, sum1, sum2, sum3, sum4, sum5, sum6, sum7;

    for (j = 0; j + 7 < N; j += 8) {
        for (block_k = 0; block_k < M; block_k += 8) {
            for (i = 0; i < N; i++) {
                if (block_k == 0) {
                    sum0 = sum1 = sum2 = sum3 = 0;
                    sum4 = sum5 = sum6 = sum7 = 0;
                } else {
                    sum0 = C[i][j];
                    sum1 = C[i][j + 1];
                    sum2 = C[i][j + 2];
                    sum3 = C[i][j + 3];
                    sum4 = C[i][j + 4];
                    sum5 = C[i][j + 5];
                    sum6 = C[i][j + 6];
                    sum7 = C[i][j + 7];
                }

                for (k = block_k; k < block_k + 8 && k < M; k++) {
                    a = A[i][k];
                    sum0 += a * B[k][j];
                    sum1 += a * B[k][j + 1];
                    sum2 += a * B[k][j + 2];
                    sum3 += a * B[k][j + 3];
                    sum4 += a * B[k][j + 4];
                    sum5 += a * B[k][j + 5];
                    sum6 += a * B[k][j + 6];
                    sum7 += a * B[k][j + 7];
                }

                C[i][j] = sum0;
                C[i][j + 1] = sum1;
                C[i][j + 2] = sum2;
                C[i][j + 3] = sum3;
                C[i][j + 4] = sum4;
                C[i][j + 5] = sum5;
                C[i][j + 6] = sum6;
                C[i][j + 7] = sum7;
            }
        }
    }

    for (; j < N; j++) {
        for (i = 0; i < N; i++) {
            sum0 = 0;
            for (k = 0; k < M; k++)
                sum0 += A[i][k] * B[k][j];
            C[i][j] = sum0;
        }
    }
}

char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

void registerFunctions()
{
    registerMulFunction(mul_submit, mul_submit_desc);

    registerMulFunction(mul, mul_desc);
}

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
