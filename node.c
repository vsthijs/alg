#include "alg.h"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void alg_free_node(ExprNode *node) {
    if (node->kind >= EXPR_ADD) {
        // has children
        for (int i = 0; i < 2; ++i) {
            if (node->children[i] != NULL) alg_free_node(node->children[i]);
        }
    }

    free(node);
}

static void alg_print_node_inner(ExprNode *node, bool parens) {
    switch (node->kind) {
        case EXPR_NUMBER: {
            if (floor(node->value) == node->value)
                printf("%ld", (long)node->value);
            else
                printf("%lf", node->value);
            // printf("%lf", node->value);
        } break;
        case EXPR_VARIABLE: {
            printf("%c", node->var);
        } break;
        case EXPR_ADD: {
            if (parens) printf("(");
            alg_print_node_inner(node->children[0], true);
            printf(" + ");
            alg_print_node_inner(node->children[1], true);
            if (parens) printf(")");
        } break;
        case EXPR_SUBTRACT: {
            if (parens) printf("(");
            alg_print_node_inner(node->children[0], true);
            printf(" - ");
            alg_print_node_inner(node->children[1], true);
            if (parens) printf(")");
        } break;
        case EXPR_MULTIPLY: {
            if (parens) printf("(");
            alg_print_node_inner(node->children[0], true);
            printf(" * ");
            alg_print_node_inner(node->children[1], true);
            if (parens) printf(")");
        } break;
        case EXPR_DIVIDE: {
            if (parens) printf("(");
            alg_print_node_inner(node->children[0], true);
            printf(" / ");
            alg_print_node_inner(node->children[1], true);
            if (parens) printf(")");
        } break;
        case EXPR_POWER: {
            if (parens) printf("(");
            alg_print_node_inner(node->children[0], true);
            printf(" ^ ");
            alg_print_node_inner(node->children[1], true);
            if (parens) printf(")");
        } break;
    }
}

void alg_print_node(ExprNode *node) {
    return alg_print_node_inner(node, false);
}
