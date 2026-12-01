#include "common.h"

struct item {
    i64 value;
    i64 count;
};

void increment(struct item **items, i64 v)
{
    for (i32 i = 0; i < arrlen((*items)); i++) {
        if ((*items)[i].value == v) {
            (*items)[i].count++;
            return;
        }
    }

    struct item new = {
        .value = v,
        .count = 1
    };

    arrput(*items, new);
}

int item_comp(const void *a, const void *b)
{
    struct item *ia = (struct item *)a;
    struct item *ib = (struct item *)b;

    if (ia->count > ib->count) return -1;
    if (ia->count < ib->count) return 1;
    return 0;
}

int neg_item_comp(const void *a, const void *b)
{
    return -item_comp(a, b);
}

void p1()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();
    autofreearr struct item *items = NULL;

	for (i32 i = 0; i < arrlen(lines); i++) {
        i64 z = atoi(lines[i]);
        increment(&items, z);
	}

    qsort(items, arrlen(items), sizeof(*items), item_comp);

    ans = items[0].value * items[1].value * items[2].value;

    printf("p1: %ld\n", ans);
}

void p2()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();
    autofreearr struct item *items = NULL;

	for (i32 i = 0; i < arrlen(lines); i++) {
        i64 z = atoi(lines[i]);
        increment(&items, z);
	}

    qsort(items, arrlen(items), sizeof(*items), neg_item_comp);

    ans = items[0].value * items[1].value * items[2].value;

    printf("p1: %ld\n", ans);
}

int main(int argc, char **argv)
{
    p1();
    rewind(stdin);
    p2();
    return 0;
}
