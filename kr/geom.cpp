#include "geom.h"

int side(Line l, Point p)
{
    double d = (l.b.x - l.a.x) * (p.y - l.a.y) - (l.b.y - l.a.y) * (p.x - l.a.x);

    if (d > 0)
        return 1;
    if (d < 0)
        return -1;
    return 0;
}

int isConvex(Point p[], int n)
{
    int i, j, k, s;
    int plus, minus;
    Line l;

    if (n < 3)
        return 0;

    // berem kazhduyu storonu mnogougolnika
    for (i = 0; i < n; i++) {
        j = i + 1;
        if (j == n)
            j = 0;   // posle poslednej vershiny idet pervaya

        l.a = p[i];
        l.b = p[j];

        plus = 0;
        minus = 0;

        // smotrim, gde lezhat ostalnye vershiny
        for (k = 0; k < n; k++) {
            if (k == i || k == j)
                continue;
            s = side(l, p[k]);
            if (s == 1)
                plus++;
            if (s == -1)
                minus++;
        }

        // tochki po obe storony - ne vypuklyj
        if (plus > 0 && minus > 0)
            return 0;
    }

    return 1;
}
