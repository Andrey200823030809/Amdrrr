#include <stdio.h>
#include <stdlib.h>
#include "geom.h"

int oshibki = 0;

// sravnivaem rezultat s ozhidaemym i pechataem OK ili OSHIBKA
void check(const char *name, int result, int expected)
{
    if (result == expected) {
        printf("OK      %s\n", name);
    } else {
        printf("OSHIBKA %s: poluchili %d, zhdali %d\n", name, result, expected);
        oshibki++;
    }
}

int main()
{
    // pryamaya ot (0,0) do (4,0) - eto os X
    Line l = {{0, 0}, {4, 0}};
    Point vyshe = {2, 3};
    Point nizhe = {2, -3};
    Point na = {7, 0};

    check("tochka sleva ot pryamoj", side(l, vyshe), 1);
    check("tochka sprava ot pryamoj", side(l, nizhe), -1);
    check("tochka na pryamoj", side(l, na), 0);

    Point kvadrat[4] = {{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    check("kvadrat", isConvex(kvadrat, 4), 1);

    Point treugolnik[3] = {{0, 0}, {5, 0}, {0, 5}};
    check("treugolnik", isConvex(treugolnik, 3), 1);

    Point pyatiugolnik[5] = {{0, 0}, {2, -1}, {4, 0}, {3, 3}, {1, 3}};
    check("pyatiugolnik", isConvex(pyatiugolnik, 5), 1);

    Point vmyatina[5] = {{0, 0}, {4, 0}, {2, 1}, {4, 4}, {0, 4}};
    check("figura s vmyatinoj", isConvex(vmyatina, 5), 0);

    Point dve[2] = {{0, 0}, {1, 1}};
    check("dve tochki", isConvex(dve, 2), 0);

    if (oshibki == 0)
        printf("Vse testy projdeny\n");
    else
        printf("Oshibok: %d\n", oshibki);

    return 0;
}
