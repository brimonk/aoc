#include "common.h"

typedef struct Wire {
    char *key;
    char **value;
} Wire;

i32 print_spaces = 0;

i64 count_paths(Wire *wires, i64 curr, u8 *visited, char *target)
{
    Wire *node = &wires[curr];
    assert(node);

    if (arrlen(node->value) == 1 && streq(node->value[0], target)) { // we found the end :)
        // printf("%*.s%s -> %s\n", print_spaces, " ", node->key, target);
        print_spaces -= 2;
        return 1;
    }

    visited[curr] = true;
    i64 count = 0;

    for (i32 i = 0; i < arrlen(node->value); i++) {
        ptrdiff_t idx = shgeti(wires, node->value[i]);
        if (!visited[idx]) {
            // printf("%*.s%s -> %s\n", print_spaces, " ", node->key, node->value[i]);
            print_spaces += 2;
            count += count_paths(wires, idx, visited, target);
        }
    }

    // backtrack
    visited[curr] = false;

    print_spaces -= 2;

    return count;
}

void p1()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();

    Wire *wires = NULL;
    sh_new_strdup(wires);

    i64 start = -1;

	for (i32 i = 0; i < arrlen(lines); i++) {
        char **strings = find_all_strs_sep(lines[i], " :");
        char *key = strings[0];
        arrdel(strings, 0);
        shput(wires, key, strings);
	}

    for (i32 i = 0; i < shlen(wires) && start == -1; i++) {
        if (streq(wires[i].key, "you")) {
            start = i;
        }
    }

    autofreearr u8 *visited = NULL;
    arrsetlen(visited, shlen(wires));
    memset(visited, 0, sizeof(*visited) * shlen(wires));

    ans = count_paths(wires, start, visited, "out");

    printf("p1: %ld\n", ans);

    shfree(wires);
}

i64 count_p2_paths(Wire *wires, char *start, char *target)
{
    autofreearr u8 *visited = NULL;
    arrsetlen(visited, shlen(wires));
    memset(visited, 0, sizeof(*visited) * shlen(wires));

    i64 start_idx = -1;

    for (i64 i = 0; i < shlen(wires); i++) {
        if (streq(wires[i].key, start)) {
            start_idx = i;
        }
    }

    return count_paths(wires, start_idx, visited, target);
}

void p2()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();

    Wire *wires = NULL;
    sh_new_strdup(wires);

	for (i32 i = 0; i < arrlen(lines); i++) {
        char **strings = find_all_strs_sep(lines[i], " :");
        char *key = strings[0];
        arrdel(strings, 0);
        shput(wires, key, strings);
	}

    printf("svr - fft %ld\n", count_p2_paths(wires, "svr", "fft"));
    printf("fft - dac %ld\n", count_p2_paths(wires, "fft", "dac"));
    printf("dac - out %ld\n", count_p2_paths(wires, "dac", "out"));

    printf("svr - dac %ld\n", count_p2_paths(wires, "svr", "dac"));
    printf("dac - fft %ld\n", count_p2_paths(wires, "dac", "fft"));
    printf("fft - out %ld\n", count_p2_paths(wires, "fft", "out"));

    printf("p2: %ld\n", ans);

    shfree(wires);
}

int main(int argc, char **argv)
{
    p1();
    rewind(stdin);
    p2();
    return 0;
}
