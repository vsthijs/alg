#include "alg.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    ExprNode *inp_expr;
    if (argc <= 1) {
        printf("usage: %s <expr>\n", argv[0]);
        printf("    Calculates the given expression. The expression can "
               "contain spaces.\n");
        return 1;
    } else if (argc == 2) {
        inp_expr = alg_parse_expr(argv[1]);
    } else {
        size_t length = 0;
        for (int i = 1; i < argc; i++) { length += strlen(argv[i]) + 1; }

        char *string = malloc(length);
        string[length - 1] = 0;

        for (int i = 1; i < argc; i++) {
            if (i != 1) strcat(string, " ");
            strcat(string, argv[i]);
        }
        inp_expr = alg_parse_expr(string);
        free(string);
    }

    ExprNode *new_expr = alg_calc_expr(inp_expr);

    alg_print_node(inp_expr);
    printf(" -> ");
    alg_print_node(new_expr);
    putchar('\n');

    alg_free_node(inp_expr);
    alg_free_node(new_expr);

    return 0;
}
