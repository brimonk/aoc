#ifndef INTCODE_H
#define INTCODE_H

#ifdef INTCODE_IMPLEMENTATION

i64 ResolveMode(i64 **intcodes, i64 mode, i64 param)
{
    switch (mode) {
        case 0: return (*intcodes)[param];
        case 1: return param;
        default: assert(0); // MISSING ADDRESSING MODE
    }
}

void RunIntcodeMachine(i64 **intcodes, i64 **input, i64 **output)
{
    bool run = true;

    i64 pc = 0;
    i64 in = 0;

    while (run && pc < arrlen((*intcodes))) {
        i64 op = (*intcodes)[pc] % 100;

        i64 param_mode_1 = (*intcodes)[pc] / 100   % 10;
        i64 param_mode_2 = (*intcodes)[pc] / 1000  % 10;
        // i64 param_mode_3 = (*intcodes)[pc] / 10000 % 10;

        switch (op) {
            case 1: {
                i64 src1 = ResolveMode(intcodes, param_mode_1, (*intcodes)[pc + 1]);
                i64 src2 = ResolveMode(intcodes, param_mode_2, (*intcodes)[pc + 2]);
                i64 dst  = (*intcodes)[pc + 3];
                (*intcodes)[dst] = src1 + src2;
                pc += 4;
                break;
            }

            case 2: {
                i64 src1 = ResolveMode(intcodes, param_mode_1, (*intcodes)[pc + 1]);
                i64 src2 = ResolveMode(intcodes, param_mode_2, (*intcodes)[pc + 2]);
                i64 dst  = (*intcodes)[pc + 3];
                (*intcodes)[dst] = src1 * src2;
                pc += 4;
                break;
            }

            case 3: { // input
                i64 dst = (*intcodes)[pc + 1];
                (*intcodes)[dst] = (*input)[in++];
                pc += 2;
                break;
            }

            case 4: { // output
                i64 val = ResolveMode(intcodes, param_mode_1, (*intcodes)[pc + 1]);
                arrput((*output), val);
                pc += 2;
                break;
            }

            case 5: { // jump-if-true
                i64 param1 = ResolveMode(intcodes, param_mode_1, (*intcodes)[pc + 1]);
                i64 param2 = ResolveMode(intcodes, param_mode_2, (*intcodes)[pc + 2]);
                if (param1 != 0) {
                    pc = param2;
                } else {
                    pc += 3;
                }
                break;
            }

            case 6: { // jump-if-false
                i64 param1 = ResolveMode(intcodes, param_mode_1, (*intcodes)[pc + 1]);
                i64 param2 = ResolveMode(intcodes, param_mode_2, (*intcodes)[pc + 2]);
                if (param1 == 0) {
                    pc = param2;
                } else {
                    pc += 3;
                }
                break;
            }

            case 7: { // less than
                i64 param1 = ResolveMode(intcodes, param_mode_1, (*intcodes)[pc + 1]);
                i64 param2 = ResolveMode(intcodes, param_mode_2, (*intcodes)[pc + 2]);
                i64 param3 = ResolveMode(intcodes,            1, (*intcodes)[pc + 3]);
                if (param1 < param2) {
                    (*intcodes)[param3] = 1;
                } else {
                    (*intcodes)[param3] = 0;
                }
                pc += 4;
                break;
            }

            case 8: { // equals
                i64 param1 = ResolveMode(intcodes, param_mode_1, (*intcodes)[pc + 1]);
                i64 param2 = ResolveMode(intcodes, param_mode_2, (*intcodes)[pc + 2]);
                i64 param3 = ResolveMode(intcodes,            1, (*intcodes)[pc + 3]); // ??
                printf("EQ %ld %ld %ld\n", param1, param2, param3);
                if (param1 == param2) {
                    (*intcodes)[param3] = 1;
                } else {
                    (*intcodes)[param3] = 0;
                }
                pc += 4;
                break;
            }

            case 99:
                run = false;
                break;

            default:
                assert(0);
        }
    }
}

#undef INTCODE_IMPLEMENTATION

#endif // INTCODE_IMPLEMENTATION

#endif // INTCODE_H
