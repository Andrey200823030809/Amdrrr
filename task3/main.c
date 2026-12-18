#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    FILE *in, *out;
    int m, n, count;
    int *a;
    int i, j, cnt;
    long long k, limit;

    /* 1. Открываем входной файл */
    in = fopen("input.txt", "r");
    if (in == NULL)
        return -1;

    /* 2. Читаем M, N и количество элементов */
    if (fscanf(in, "%d %d %d", &m, &n, &count) != 3) {
        fclose(in);
        return -2;
    }

    /* 3. Проверяем условия, при которых задача не решается */
    if (n == 0 || m > n || count < 0) {
        fclose(in);
        return -3;
    }

    /* 4. Выделяем память под массив */
    a = (int *)malloc((count > 0 ? count : 1) * sizeof(int));
    if (a == NULL) {
        fclose(in);
        return -4;
    }

    /* 5. Читаем элементы массива */
    for (i = 0; i < count; i++) {
        if (fscanf(in, "%d", &a[i]) != 1) {
            free(a);
            fclose(in);
            return -5;
        }
    }
    fclose(in);

    /* 6. Вычисляем множитель M/N (целочисленное деление, как в C) */
    k = (long long)m / n;

    /* 7. Обрабатываем элементы слева направо */
    for (i = 0; i < count; i++) {
        if (a[i] >= m && a[i] <= n) {
            limit = (long long)a[i] * k;
            cnt = 0;
            for (j = i + 1; j < count; j++) {
                if (a[j] >= m && a[j] <= n && a[j] < limit)
                    cnt++;
            }
            a[i] = cnt;
        }
    }

    /* 8. Открываем выходной файл и записываем результат */
    out = fopen("output.txt", "w");
    if (out == NULL) {
        free(a);
        return -6;
    }

    for (i = 0; i < count; i++) {
        if (i > 0)
            fprintf(out, " ");
        fprintf(out, "%d", a[i]);
    }

    fclose(out);
    free(a);
    return 0;
}
