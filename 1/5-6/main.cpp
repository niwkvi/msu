#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#pragma warning(disable : 4996)

typedef struct Point {
    double x, y;
} Point;

typedef struct Circle {
    double x, y, r;
} Circle;

int input(FILE *f_in, Point **point, int *num) {
    if (fscanf(f_in, "%d", num) != 1) return -1;
    if (*num <= 0) return -1;

    *point = (Point *)calloc(*num, sizeof(Point));
    if (*point == NULL) return -1;

    for (int i = 0; i < *num; i++) {
        if (fscanf(f_in, "%lf %lf", &(*point)[i].x, &(*point)[i].y) != 2) {
            free(*point);
            return -1;
        }
    }

    return 0;
}

double dist(Point a, double x, double y) {
    return sqrt((a.x - x) * (a.x - x) + (a.y - y) * (a.y - y));
}

// Кандидат (x, y, r): берем, если он накрывает все точки и меньше текущего
void try_circle(Point *point, int num, double x, double y, double r, Circle *circle) {
    for (int k = 0; k < num; k++) {
        if (dist(point[k], x, y) > r + 1e-9) return;
    }
    if (circle->r < 0 || r < circle->r) {
        circle->x = x;
        circle->y = y;
        circle->r = r;
    }
}

void find_min_circle(Point *point, Circle *circle, int num) {
    circle->x = point[0].x;
    circle->y = point[0].y;
    circle->r = num == 1 ? 0 : -1;
    // Круги, у которых две точки задают диаметр
    for (int i = 0; i < num - 1; i++) {
        for (int j = i + 1; j < num; j++) {
            double x = (point[i].x + point[j].x) / 2, y = (point[i].y + point[j].y) / 2;
            try_circle(point, num, x, y, dist(point[i], x, y), circle);
        }
    }
    // Описанные окружности троек точек
    for (int i = 0; i < num - 2; i++) {
        for (int j = i + 1; j < num - 1; j++) {
            for (int k = j + 1; k < num; k++) {
                Point a = point[i], b = point[j], c = point[k];
                double d = 2 * (a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y));
                if (fabs(d) < 1e-12) continue; // Точки на одной прямой
                double a2 = a.x * a.x + a.y * a.y, b2 = b.x * b.x + b.y * b.y, c2 = c.x * c.x + c.y * c.y;
                double x = (a2 * (b.y - c.y) + b2 * (c.y - a.y) + c2 * (a.y - b.y)) / d;
                double y = (a2 * (c.x - b.x) + b2 * (a.x - c.x) + c2 * (b.x - a.x)) / d;
                try_circle(point, num, x, y, dist(a, x, y), circle);
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) return -1;

    FILE *f_in, *f_out;
    int num = 0, err = 0;
    Point *point = NULL;
    Circle *circle = NULL;

    f_in = fopen(argv[1], "r");
    f_out = fopen(argv[2], "w");
    if (f_in == NULL || f_out == NULL) return -1;

    err = input(f_in, &point, &num);
    if (err != 0) return -1;

    circle = (Circle *)calloc(1, sizeof(Circle));

    find_min_circle(point, circle, num);

    fprintf(f_out, "%lf %lf %lf", circle->x, circle->y, circle->r);

    free(point);
    free(circle);

    fclose(f_in);
    fclose(f_out);

    return 0;
}
