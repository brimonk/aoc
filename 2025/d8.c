#include "common.h"

typedef struct JunctionBox {
    i32 *arr;
    struct JunctionBox *connections;
} JunctionBox;

i64 compute_junction_distance(i32 *a, i32 *b)
{
    i64 ans = 0;
    ans += (a[0] - b[0]) * (a[0] - b[0]);
    ans += (a[1] - b[1]) * (a[1] - b[1]);
    ans += (a[2] - b[2]) * (a[2] - b[2]);
    return ans;
}

void p1()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();

    JunctionBox *boxes = NULL;

	for (i32 i = 0; i < arrlen(lines); i++) {
        JunctionBox curr = {
            .arr = find_all_i32s(lines[i]),
            .connections = NULL
        };

        arrput(boxes, curr);
	}

    printf("p1: %ld\n", ans);

    for (i32 i = 0; i < arrlen(boxes); i++) {
        arrfree(boxes[i].arr);
        arrfree(boxes[i].connections);
    }
    arrfree(boxes);
}

void p2()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();

	for (i32 i = 0; i < arrlen(lines); i++) {
	}

    printf("p2: %ld\n", ans);
}

int main(int argc, char **argv)
{
    p1();
    rewind(stdin);
    p2();
    return 0;
}
