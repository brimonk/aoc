#ifndef COMMON_VISUALIZATION
#define COMMON_AOC_MAIN
#endif // COMMON_VISUALIZATION
#include "common.h"

bool CheckBarcode(char *barcode, char *instructions)
{
    i32 instruction_ptr = 0;
    for (char *s = barcode; *s; s++) {
        if (*s != instructions[instruction_ptr++ % strlen(instructions)] && *s != '?') {
            return false;
        }
    }
    return true;
}

i64 CountInstructions(char *barcode)
{
    // As a first, and probably bad attempt, we just try every single combination.

    char colors[] = { 'r', 'o', 'y', 'g', 'b', 'v' };
    i32 curr[BUFSMALL] = { 0 };
    char test_code[BUFSMALL] = { 0 };
    size_t test_code_len = 1;

    assert(ARRSIZE(curr) > strlen(barcode));

    bool test_passed = false;

    do {
        restart:
        // write our test_code using integers
        for (i32 i = test_code_len - 1; i >= 0; i--) {
            if (curr[i] >= ARRSIZE(colors)) {
                if (curr[0] >= ARRSIZE(colors)) {
                    test_code_len++; // next time, we have to do more characters
                }
                curr[i] = 0;
                if (i > 0) {
                    curr[i - 1]++;
                }
                goto restart;
            }
        }

        // write out the real string into our test_code buffer
        for (i32 i = 0; i < test_code_len; i++) {
            test_code[i] = colors[curr[i]];
        }

        test_passed = CheckBarcode(barcode, test_code);
        curr[test_code_len - 1]++;
    } while (!test_passed);

    i64 instruction_len = strlen(test_code);

    return instruction_len;
}

i64 p1(char **lines)
{
    i64 ans = 0;
	for (i32 i = 0; i < arrlen(lines); i++) {
        i64 instr = CountInstructions(lines[i]);
        ans += instr;
	}
    return ans;
}

i64 CountInstructions2(char *barcode)
{
    // Maybe the better idea for this is to try to construct VALID BARCODES of varying lengths,
    // given the input barcode string. Whenever there's a conflict (length of 4 would need both 'r'
    // and 'y' in position 2), we increase the length of the barcode and attempt again.
    //
    // Then, I think if we're left with any '?' after that, we just make it an 'r' or something. It
    // can't be a dupe because the spacing needs it, but it could be whatever.

    char *guess = calloc(1, strlen(barcode) + 1);
    assert(guess != NULL);

    for (i32 i = 1; i <= strlen(barcode); i++) {
        memset(guess, '?', i);

        bool found = true;
        i32 curr = 0;
        for (char *s = barcode; *s; s++) {
            if (*s == '?' && guess[curr % i] == '?') {
                ;
            } else if (*s == '?' && guess[curr % i] != '?') {
                ;
            } else if (*s != '?' && guess[curr % i] == '?') {
                guess[curr % i] = *s; // has to be this, otherwise initial barcode won't match
            } else if (*s != '?' && guess[curr % i] != '?') {
                if (*s != guess[curr % i]) {
                    // we require a real instruction, but our guess has one filled in already
                    found = false;
                    break;
                }
            }

            curr++;
        }

        if (found) {
            break;
        }
    }

    i64 ans = strlen(guess);

    return ans;
}

i64 p2(char **lines)
{
    i64 ans = 0;
    autofree char *whole_buffer = NULL;
    size_t whole_buffer_size = 0;
    FILE *fp = open_memstream(&whole_buffer, &whole_buffer_size);
	for (i32 i = 0; i < arrlen(lines); i++) {
        fprintf(fp, "%s", lines[i]);
	}
    fclose(fp);
    ans = CountInstructions2(whole_buffer);
    return ans;
}
