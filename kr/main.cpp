#include <stdio.h>
#include <stdlib.h>
#include "geom.h"

int main()
{
    FILE *f;
    Point p[1000];
    int n = 0;

    f = fopen("input.txt", "r");
    if (f == NULL) {
        printf("Ne udalos otkryt fajl input.txt\n");
        return 1;
    }

    // chitaem tochki: v kazhdoj stroke x i y
    while (n < 1000 && fscanf(f, "%lf %lf", &p[n].x, &p[n].y) == 2)
        n++;
    fclose(f);

    if (n < 3) {
        printf("Malo tochek, eto ne mnogougolnik\n");
        return 0;
    }

    if (isConvex(p, n) == 1)
        printf("Mnogougolnik vypuklyj\n");
    else
        printf("Mnogougolnik ne vypuklyj\n");

    return 0;
}
