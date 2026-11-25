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

bool ContainsPoint(i64 **points, i64 x, i64 y)
{
    for (i32 i = 0; i < arrlen(points); i++) {
        if (points[i][0] == x && points[i][0] == y) {
            return true;
        }
    }
    return false;
}

bool HasOnlyRedGreenTilesInRect(i64 **points, i64 x1, i64 y1, i64 x2, i64 y2)
{
    // this is so retarded
    for (i64 xx = MIN(x1, x2); xx <= MAX(x1, x2); xx++) {
        for (i64 yy = MIN(y1, y2); yy <= MAX(y1, y2); yy++) {
            if (!ContainsPoint(points, xx, yy)) {
                return false;
            }
        }
    }
    return true;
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

    // NOTE This is dumb, but I wanted to get a solution here before 2026's AOC. We just send it
    // here, and just make a TON of points, and iterate over all of them. Surely, we won't have
    // more than 2BLN.

    i32 red_tiles_limit = arrlen(points);
    for (i32 i = 0; i < red_tiles_limit; i++) {
        i64 *p1 = points[(i + 0) % red_tiles_limit];
        i64 *p2 = points[(i + 1) % red_tiles_limit];

        // ConnectRectangle(&points, p1[0], p1[1], p2[0], p2[1]);

        if (p1[0] == p2[0]) { // X coordinate is the same
            for (i32 j = MIN(p1[1], p2[1]); j < MAX(p1[1], p2[1]); j++) {
                i64 *newpoints = NULL;
                arrput(newpoints, p1[0]);
                arrput(newpoints, j);
                arrput(points, newpoints);
            }
        } else { // Y coordinate is the same
            for (i32 j = MIN(p1[0], p2[0]); j < MAX(p1[0], p2[0]); j++) {
                i64 *newpoints = NULL;
                arrput(newpoints, j);
                arrput(newpoints, p1[0]);
                arrput(points, newpoints);
            }
        }
    }

    i64 max = LONG_MIN;

    for (i32 i = 0; i < red_tiles_limit; i++) {
        for (i32 j = 0; j < red_tiles_limit; j++) {
            if (i == j)
                continue;

            // For the problem description, we only consider points that construct a rectangle ONLY
            // with internal red-green tiles. So, we check that in the MOST EXPENSIVE WAY EVER.
            //
            // Open to better ideas for doing this part.

            if (!HasOnlyRedGreenTilesInRect(points, points[i][0], points[i][1], points[j][0], points[j][1])) {
                continue;
            }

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
