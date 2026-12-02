#include "common.h"

static char ORDER[] = "roygbv";

i32 GetLengthToNextColor(char c, i64 pos)
{
    i64 curr = pos + 1;
    while (c != ORDER[curr % strlen(ORDER)]) {
        curr++;
    }
    return curr - pos;
}

void p1()
{
    i64 ans = 0;
    i64 pos = 0;

	autofreelines char **lines = read_all_lines();
    char *program = lines[0];

    for (char *s = program; *s; s++) {
        i32 d = GetLengthToNextColor(*s, pos);
        pos += d;
    }

    ans = pos;

    printf("p1: %ld\n", ans);
}

void p2()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();
    char *program = lines[0];

    // NOTE I think you can just do all of the things "in the best order".
    // r, v, b, g, y, o, and I think that'll just give you the correct answer every time.
    //
    // UPDATE FROM AFTER SOLVING
    //
    // You totally can.

    char *longest_order = "rvbgyo";
    i64 pos = 0;

    for (char *t = longest_order; *t; t++) {
        for (char *s = program; *s; s++) {
            if (*s == *t) {
                i32 d = GetLengthToNextColor(*s, pos);
                pos += d;
            }
        }
    }

    ans = pos;

    printf("p2: %ld\n", ans);
}

int main(int argc, char **argv)
{
    p1();
    rewind(stdin);
    p2();
    return 0;
}
