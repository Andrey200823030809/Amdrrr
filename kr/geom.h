#ifndef GEOM_H
#define GEOM_H

// tochka na ploskosti
struct Point {
    double x;
    double y;
};

// pryamaya, zadannaya dvumya tochkami
struct Line {
    Point a;
    Point b;
};

// s kakoj storony ot pryamoj lezhit tochka p:
//  1 - sleva, -1 - sprava, 0 - na samoj pryamoj
int side(Line l, Point p);

// proverka mnogougolnika na vypuklost
// p - massiv vershin po poryadku, n - ih kolichestvo
// vozvrashchaet 1 - vypuklyj, 0 - ne vypuklyj
int isConvex(Point p[], int n);

#endif
