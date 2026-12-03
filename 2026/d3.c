#include "common.h"

i32 CountSquares(char **lines, i32 row, i32 col)
{
    i32 squares = 0;

    assert(lines[row][col] == '#');

    // first, find another '#' in the row
    for (i32 i = col + 1; i < strlen(lines[row]) && lines[row][i]; i++) {
        if (lines[row][i] == '#') {
            // then we attempt to find other '#' in lines[x][col]
            for (i32 j = row + 1; j < arrlen(lines) && lines[j][col]; j++) {
                if (lines[j][col] == '#') {
                    // now we can finally check if we have a square, by checking lines[j][i] for a
                    // '#'
                    if (lines[j][i] == '#') {
                        // squares have the same length and width, lol
                        if (j - row == i - col) {
                            squares++;
                        }
                    }
                }
            }

        }
    }

    return squares;
}

void p1()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();

    // How many squares does the input have?

	for (i32 i = 0; i < arrlen(lines); i++) {
        for (i32 j = 0; j < strlen(lines[i]); j++) {
            if (lines[i][j] == '#') {
                ans += CountSquares(lines, i, j);
            }
        }
	}

    printf("p1: %ld\n", ans);
}

bool CheckForOtherTrees(char **lines, i32 x0, i32 y0, i32 x1, i32 y1)
{
    i32 dx = x1 - x0;
    i32 dy = y1 - y0;

    i32 x2 = x0 - dy;
    i32 y2 = y0 + dx;
    i32 x3 = x1 - dy;
    i32 y3 = y1 + dx;

    if (y2 < 0 || y2 >= arrlen(lines)) return false;
    if (y3 < 0 || y3 >= arrlen(lines)) return false;
    if (x2 < 0 || x2 >= strlen(lines[y2])) return false;
    if (x3 < 0 || x3 >= strlen(lines[y3])) return false;

    return lines[y0][x0] == '#' && lines[y1][x1] == '#' &&
           lines[y2][x2] == '#' && lines[y3][x3] == '#';
}

void p2()
{
    i64 ans = 0;
	autofreelines char **lines = read_all_lines();

    // Trying to "N^2 over the input", and take the dy/dx from the N^2'ds, and attempting to find
    // the other two points for a square. I think that'll be enough, and it won't be too expensive
    // time wise.

	for (i32 i = 0; i < arrlen(lines); i++) {
        for (i32 j = 0; j < strlen(lines[i]); j++) {
            if (lines[i][j] == '#') {

                for (i32 k = i; k < arrlen(lines); k++) { // start in the same row, so we get grid
                                                          // trees easily
                    for (i32 m = j + 1; m < strlen(lines[k]); m++) {

                        if (lines[k][m] == '#') {
                            if (CheckForOtherTrees(lines, j, i, m, k)) {
                                ans++;
                            }
                        }

                    }
                }

            }
        }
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
