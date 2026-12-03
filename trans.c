#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    int block_row, block_col, row, col;
    int a0, a1, a2, a3, a4, a5, a6, a7;

    if (M == 32 && N == 32) {
        for (block_row = 0; block_row < N; block_row += 8) {
            for (block_col = 0; block_col < M; block_col += 8) {
                for (row = block_row; row < block_row + 8; row++) {
                    a0 = A[row][block_col];
                    a1 = A[row][block_col + 1];
                    a2 = A[row][block_col + 2];
                    a3 = A[row][block_col + 3];
                    a4 = A[row][block_col + 4];
                    a5 = A[row][block_col + 5];
                    a6 = A[row][block_col + 6];
                    a7 = A[row][block_col + 7];
                    B[block_col][row] = a0;
                    B[block_col + 1][row] = a1;
                    B[block_col + 2][row] = a2;
                    B[block_col + 3][row] = a3;
                    B[block_col + 4][row] = a4;
                    B[block_col + 5][row] = a5;
                    B[block_col + 6][row] = a6;
                    B[block_col + 7][row] = a7;
                }
            }
        }
    } else if (M == 64 && N == 64) {
        for (block_row = 0; block_row < N; block_row += 8) {
            for (block_col = 0; block_col < M; block_col += 8) {
                for (row = block_row; row < block_row + 4; row++) {
                    a0 = A[row][block_col];
                    a1 = A[row][block_col + 1];
                    a2 = A[row][block_col + 2];
                    a3 = A[row][block_col + 3];
                    a4 = A[row][block_col + 4];
                    a5 = A[row][block_col + 5];
                    a6 = A[row][block_col + 6];
                    a7 = A[row][block_col + 7];
                    B[block_col][row] = a0;
                    B[block_col + 1][row] = a1;
                    B[block_col + 2][row] = a2;
                    B[block_col + 3][row] = a3;
                    B[block_col][row + 4] = a4;
                    B[block_col + 1][row + 4] = a5;
                    B[block_col + 2][row + 4] = a6;
                    B[block_col + 3][row + 4] = a7;
                }

                for (col = block_col; col < block_col + 4; col++) {
                    a0 = B[col][block_row + 4];
                    a1 = B[col][block_row + 5];
                    a2 = B[col][block_row + 6];
                    a3 = B[col][block_row + 7];
                    a4 = A[block_row + 4][col];
                    a5 = A[block_row + 5][col];
                    a6 = A[block_row + 6][col];
                    a7 = A[block_row + 7][col];
                    B[col][block_row + 4] = a4;
                    B[col][block_row + 5] = a5;
                    B[col][block_row + 6] = a6;
                    B[col][block_row + 7] = a7;
                    B[col + 4][block_row] = a0;
                    B[col + 4][block_row + 1] = a1;
                    B[col + 4][block_row + 2] = a2;
                    B[col + 4][block_row + 3] = a3;
                }

                for (row = block_row + 4; row < block_row + 8; row++) {
                    a0 = A[row][block_col + 4];
                    a1 = A[row][block_col + 5];
                    a2 = A[row][block_col + 6];
                    a3 = A[row][block_col + 7];
                    B[block_col + 4][row] = a0;
                    B[block_col + 5][row] = a1;
                    B[block_col + 6][row] = a2;
                    B[block_col + 7][row] = a3;
                }
            }
        }
    } else {
        for (block_row = 0; block_row < N; block_row += 17) {
            for (block_col = 0; block_col < M; block_col += 17) {
                for (row = block_row; row < N && row < block_row + 17; row++) {
                    for (col = block_col; col < M && col < block_col + 17; col++) {
                        a0 = A[row][col];
                        B[col][row] = a0;
                    }
                }
            }
        }
    }
}

char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

void registerFunctions()
{
    registerTransFunction(transpose_submit, transpose_submit_desc);

    registerTransFunction(trans, trans_desc);

}

int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}
