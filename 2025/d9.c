#include "common.h"

// compute_area: i don't think this is necessary, but I was getting weird results
i64 compute_area(i64 *p, i64 *q)
{
    i64 ans = 0;
    if (p[0] > q[0])
        ans = (1 + p[0] - q[0]) * (1 + p[1] - q[1]);
    else
        ans = (1 + q[0] - p[0]) * (1 + q[1] - p[1]);
    return ans;
}

void p1()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();

    autofreearr i64 **points = NULL;

	for (i32 i = 0; i < arrlen(lines); i++) {
        i64 *z = find_all_i64s(lines[i]);
        arrput(points, z);
	}

    i64 max = LONG_MIN;

    for (i32 i = 0; i < arrlen(points); i++) {
        for (i32 j = 0; j < arrlen(points); j++) {
            if (i == j)
                continue;
            i64 area = compute_area(points[i], points[j]);
            if (area > max)
                max = area;
        }
    }

    ans = max;

    printf("p1: %ld\n", ans);

    for (i32 i = 0; i < arrlen(points); i++)
        arrfree(points[i]);
}

void p2()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();

    autofreearr i64 **points = NULL;

	for (i32 i = 0; i < arrlen(lines); i++) {
        i64 *z = find_all_i64s(lines[i]);
        arrput(points, z);
	}

    i64 max = LONG_MIN;

    for (i32 i = 0; i < arrlen(points); i++) {
        for (i32 j = 0; j < arrlen(points); j++) {
            if (i == j)
                continue;
            i64 area = compute_area(points[i], points[j]);
            if (area > max)
                max = area;
        }
    }

    ans = max;

    printf("p2: %ld\n", ans);

    for (i32 i = 0; i < arrlen(points); i++)
        arrfree(points[i]);
}

int main(int argc, char **argv)
{
    p1();
    rewind(stdin);
    p2();
    return 0;
}
