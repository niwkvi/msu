#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma warning(disable : 4996)

int input(FILE *f_in, int **arr, int *len) {
    if (fscanf(f_in, "%d", len) != 1) return -1;
    if (*len <= 0) return -1;

    *arr = (int *)malloc(*len * sizeof(int));
    if (*arr == NULL) return -1;

    for (int i = 0; i < *len; i++) {
        if (fscanf(f_in, "%d", &(*arr)[i]) != 1) {
            free(*arr);
            return -1;
        }
    }

    return 0;
}

int print(FILE *f_out, int *arr, int len) {
    fprintf(f_out, "%d ", len);
    for (int i = 0; i < len; i++) fprintf(f_out, "%d ", arr[i]);
    fprintf(f_out, "\n");
    return 0;
}

int plus_1(FILE *f_out, int *arr, int len) {
    int carry = 1;
    int *res = NULL;
    res = (int *)calloc(len + 1, sizeof(int)); // Лишний разряд для переноса: 99 + 1 = 100
    if (res == NULL) return -1;
    for (int i = len - 1; i >= 0; i--) {
        res[i + 1] = (arr[i] + carry) % 10;
        carry = (arr[i] + carry) / 10;
    }
    res[0] = carry;
    if (carry)
        print(f_out, res, len + 1);
    else
        print(f_out, res + 1, len);
    free(res);
    return 0;
}

int minus_1(FILE *f_out, int *arr, int len) {
    int pos = len - 1;
    int *res = NULL;
    res = (int *)malloc(len * sizeof(int));
    if (res == NULL) return -1;
    memcpy(res, arr, len * sizeof(int));
    while (pos >= 0 && res[pos] == 0) res[pos--] = 9;
    if (pos < 0)
        fprintf(f_out, "1 -1\n"); // Случай 0 - 1
    else {
        res[pos]--;
        print(f_out, res, len);
    }
    free(res);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 3) return -1;

    FILE *f_in, *f_out;
    int len = 0, err = 0;
    int *arr = NULL;

    f_in = fopen(argv[1], "r");
    f_out = fopen(argv[2], "w");
    if (f_in == NULL || f_out == NULL) return -1;

    err = input(f_in, &arr, &len);
    if (err != 0) return -1;

    err = plus_1(f_out, arr, len);
    if (err != 0) return -1;

    err = minus_1(f_out, arr, len);
    if (err != 0) return -1;

    free(arr);

    fclose(f_in);
    fclose(f_out);

    return 0;
}
