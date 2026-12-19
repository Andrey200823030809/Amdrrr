#include <stdio.h>
#include <stdlib.h>

/* Функция меняет элементы массива по условию задачи.
   a - массив, n - количество элементов, m - число M */
void change(int *a, int n, int m)
{
    int i, j;
    int best;          /* индекс самого близкого элемента */
    long long d;       /* разница между элементами */
    long long bestd;   /* самая маленькая разница */

    /* идём с конца массива к началу */
    for (i = n - 1; i >= 0; i--) {
        if (a[i] < m)            /* элемент не из подмножества */
            continue;            /* его не трогаем */

        best = -1;               /* пока ничего не нашли */
        bestd = 0;

        /* ищем среди элементов левее i */
        for (j = 0; j < i; j++) {
            if (a[j] >= m) {     /* только из подмножества */
                d = (long long)a[j] - a[i];
                if (d < 0)
                    d = -d;      /* модуль разницы */
                if (best == -1 || d <= bestd) {
                    best = j;
                    bestd = d;
                }
            }
        }

        if (best != -1)          /* если нашли - заменяем */
            a[i] = a[best];
    }
}

int main(void)
{
    FILE *in, *out;
    int m, n, i;
    int *a;

    printf("Программа заменяет элементы, не меньшие M, на самый близкий по значению элемент левее\n");

    in = fopen("input.txt", "r");
    if (in == NULL) {
        printf("Не удалось открыть input.txt\n");
        return -1;
    }

    if (fscanf(in, "%d %d", &m, &n) != 2) {
        printf("В файле меньше двух чисел\n");
        fclose(in);
        return -2;
    }

    if (n < 0) {
        printf("Количество элементов не может быть отрицательным\n");
        fclose(in);
        return -3;
    }

    a = (int *)malloc((n > 0 ? n : 1) * sizeof(int));
    if (a == NULL) {
        printf("Не хватило памяти\n");
        fclose(in);
        return -4;
    }

    for (i = 0; i < n; i++) {
        if (fscanf(in, "%d", &a[i]) != 1) {
            printf("В файле меньше элементов, чем указано\n");
            free(a);
            fclose(in);
            return -5;
        }
    }
    fclose(in);

    change(a, n, m);

    out = fopen("output.txt", "w");
    if (out == NULL) {
        printf("Не удалось открыть output.txt\n");
        free(a);
        return -6;
    }

    for (i = 0; i < n; i++) {
        if (i > 0)
            fprintf(out, " ");
        fprintf(out, "%d", a[i]);
    }

    fclose(out);
    free(a);
    return 0;
}
