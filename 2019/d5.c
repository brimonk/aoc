#include "common.h"

#define INTCODE_IMPLEMENTATION
#include "intcode.h"

void p1(char *program_file)
{
    i64 ans = 0;

    FILE *pfp = fopen(program_file, "r");

    autofreelines char **program_text = read_all_lines_from_file(pfp);

    fclose(pfp);

    autofreearr i64 *program = find_all_i64s(program_text[0]);
    autofreearr i64 *input   = find_all_i64s("1");
    autofreearr i64 *output  = NULL;

    RunIntcodeMachine(&program, &input, &output);

    for (i32 i = 0; i < arrlen(output); i++) {
        if (output[i] != 0) {
            ans = output[i];
        }
    }

    printf("p1: %ld\n", ans);
}

void p2(char *program_file)
{
    i64 ans = 0;

    FILE *pfp = fopen(program_file, "r");

    autofreelines char **program_text = read_all_lines_from_file(pfp);

    fclose(pfp);

    autofreearr i64 *program = find_all_i64s(program_text[0]);
    autofreearr i64 *input   = find_all_i64s("5");
    autofreearr i64 *output  = NULL;

    RunIntcodeMachine(&program, &input, &output);

    for (i32 i = 0; i < arrlen(output); i++) {
        printf("%ld\n", output[i]);
        if (output[i] != 0) {
            ans = output[i];
        }
    }

    printf("p2: %ld\n", ans);
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "%s <program>\n", argv[0]);
        exit(1);
    }

    p1(argv[1]);
    p2(argv[1]);
    return 0;
}
