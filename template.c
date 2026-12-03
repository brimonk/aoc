#include "common.h"

i64 p1()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();

	for (i32 i = 0; i < arrlen(lines); i++) {
	}

    return ans;
}

void p2()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();

	for (i32 i = 0; i < arrlen(lines); i++) {
	}

    return ans;
}

int main(int argc, char **argv)
{
    i64 ans = 0;
    ans = p1();
    printf("p1: %ld\n", ans);
    rewind(stdin);
    ans = p2();
    printf("p2: %ld\n", ans);
}
