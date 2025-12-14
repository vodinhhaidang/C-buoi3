#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

void printMatrix(int a[MAX][MAX], int r, int c, const char *name) {
    printf("\n%s (%dx%d):\n", name, r, c);
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++)
            printf("%6d ", a[i][j]);
        printf("\n");
    }
}

int main() {
    FILE *f = fopen("Book2.csv", "r");
    if (!f) {
        printf("Khong mo duoc file!\n");
        return 1;
    }

    int A[MAX][MAX], B[MAX][MAX];
    int r1 = 0, c1 = 0, r2 = 0, c2 = 0;
    char line[256];

    /* Đọc ma trận 1 */
    fgets(line, sizeof(line), f); // bỏ dòng "matran1,,"
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "matran2", 7) == 0)
            break;

        c1 = 0;
        char *token = strtok(line, ",");
        while (token) {
            A[r1][c1++] = atoi(token);
            token = strtok(NULL, ",");
        }
        r1++;
    }

    /* Đọc ma trận 2 */
    while (fgets(line, sizeof(line), f)) {
        c2 = 0;
        char *token = strtok(line, ",");
        while (token) {
            B[r2][c2++] = atoi(token);
            token = strtok(NULL, ",");
        }
        r2++;
    }

    fclose(f);

    printMatrix(A, r1, c1, "Ma tran A");
    printMatrix(B, r2, c2, "Ma tran B");

    /* Cộng & Trừ */
    if (r1 == r2 && c1 == c2) {
        int sum[MAX][MAX], diff[MAX][MAX];
        for (int i = 0; i < r1; i++)
            for (int j = 0; j < c1; j++) {
                sum[i][j] = A[i][j] + B[i][j];
                diff[i][j] = A[i][j] - B[i][j];
            }

        printMatrix(sum, r1, c1, "A + B");
        printMatrix(diff, r1, c1, "A - B");
    } else {
        printf("\nKhong the cong/tru (khac kich thuoc)\n");
    }

    /* Nhân */
    if (c1 == r2) {
        int mul[MAX][MAX] = {0};
        for (int i = 0; i < r1; i++)
            for (int j = 0; j < c2; j++)
                for (int k = 0; k < c1; k++)
                    mul[i][j] += A[i][k] * B[k][j];

        printMatrix(mul, r1, c2, "A * B");
    } else {
        printf("\nKhong the nhan (so cot A != so dong B)\n");
    }

    return 0;
}
