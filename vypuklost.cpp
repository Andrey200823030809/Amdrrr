#include <stdio.h>
#include <stdlib.h>

int main()
{
    FILE *f;
    double x[1000], y[1000];
    int n = 0, i, j, k;
    int plus, minus;
    int vypuklyj = 1;
    double d;

    f = fopen("input.txt", "r");
    if (f == NULL) {
        printf("Ne udalos otkryt fajl input.txt\n");
        return 1;
    }

    // chitaem tochki: v kazhdoj stroke x i y
    while (fscanf(f, "%lf %lf", &x[n], &y[n]) == 2)
        n++;
    fclose(f);

    if (n < 3) {
        printf("Malo tochek, eto ne mnogougolnik\n");
        return 0;
    }

    // berem kazhduyu storonu: vershina i i sleduyushchaya vershina j
    for (i = 0; i < n; i++) {
        j = i + 1;
        if (j == n)
            j = 0;   // posle poslednej vershiny idet pervaya

        plus = 0;
        minus = 0;

        // smotrim, s kakoj storony ot linii lezhat ostalnye tochki
        for (k = 0; k < n; k++) {
            if (k == i || k == j)
                continue;

            // znak d pokazyvaet storonu: d > 0 - sleva, d < 0 - sprava
            d = (x[j] - x[i]) * (y[k] - y[i]) - (y[j] - y[i]) * (x[k] - x[i]);

            if (d > 0)
                plus++;
            if (d < 0)
                minus++;
        }

        // esli est tochki s obeih storon - mnogougolnik ne vypuklyj
        if (plus > 0 && minus > 0)
            vypuklyj = 0;
    }

    if (vypuklyj == 1)
        printf("Mnogougolnik vypuklyj\n");
    else
        printf("Mnogougolnik ne vypuklyj\n");

    return 0;
}
