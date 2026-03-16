#include "alg.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

ExprNode *alg_calc_expr(ExprNode *tree) {
    if (tree->kind >= EXPR_ADD) {
        ExprNode *left = alg_calc_expr(tree->children[0]);
        ExprNode *right = alg_calc_expr(tree->children[1]);
        ExprNode *new = malloc(sizeof(ExprNode));
        new->kind = tree->kind;
        new->children[0] = left;
        new->children[1] = right;
        // alg_print_node(new);
        // printf(" -> ");
        if (left->kind == EXPR_NUMBER && right->kind == EXPR_NUMBER) {
            new->kind = EXPR_NUMBER;
            switch (tree->kind) {
                case EXPR_NUMBER:
                case EXPR_VARIABLE:
                    printf("unreachable\n");
                    abort(); // unreachable

                case EXPR_ADD: new->value = left->value + right->value; break;
                case EXPR_SUBTRACT:
                    new->value = left->value - right->value;
                    break;
                case EXPR_MULTIPLY:
                    new->value = left->value * right->value;
                    break;
                case EXPR_DIVIDE:
                    new->value = left->value / right->value;
                    break;
                case EXPR_POWER:
                    new->value = pow(left->value, right->value);
                    break;
            }
            // printf("%lf\n", new->value);
            return new;
        } else {
            new->kind = tree->kind;
            new->children[0] = left;
            new->children[1] = right;
            return new;
        }
    } else {
        ExprNode*new_node = malloc(sizeof(ExprNode));
        *new_node = *tree;
        return new_node;
    }
}
