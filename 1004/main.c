#include <stdio.h>
#include <math.h>

typedef struct Point {
    int x, y;
} Point;

double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

int main() {
    int T;

    scanf("%d", &T);

    while (T--) {
        int N, ans = 0;
        Point p1, p2;

        scanf("%d %d %d %d", &p1.x, &p1.y, &p2.x, &p2.y);
        scanf("%d", &N);

        while (N--) {
            Point c;
            int r;

            scanf("%d %d %d", &c.x, &c.y, &r);

            ans += (distance(p1, c) <= r) ^ (distance(p2, c) <= r);
        }

        printf("%d\n", ans);
    }

    return 0;
}