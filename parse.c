#include "alg.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
    const char *source;
    size_t idx;
} Parser;

static void skip_ws(Parser *p) {
    while (isspace(p->source[p->idx]) && p->source[p->idx] != 0) p->idx++;
}

static bool match(Parser *p, const char *seq) {
    for (int i = 0; seq[i] != 0 && p->source[p->idx + i] != 0; i++) {
        if (seq[i] != p->source[p->idx + i]) return false;
    }
    return true;
}

static char consume(Parser *p) {
    return p->source[p->idx++];
}

static char peek(Parser *p) {
    return p->source[p->idx];
}

static ExprNode *toplevel(Parser *p);

static ExprNode *atom(Parser *p) {
    // On error, this function must restore the state to before executing this
    // function. Because multiplicative() uses this function that way.
    skip_ws(p);
    if (isalpha(peek(p))) {
        ExprNode *var = malloc(sizeof(ExprNode));
        var->kind = EXPR_VARIABLE;
        var->var = consume(p);
        return var;
    } else if (isdigit(peek(p))) {
        ExprNode *var = malloc(sizeof(ExprNode));
        var->kind = EXPR_NUMBER;
        const char *start = &p->source[p->idx];
        char *end = NULL;
        var->value = strtod(start, &end);
        p->idx += end - start;
        return var;
    } else if (peek(p) == '(') {
        size_t idx_bak = p->idx;
        consume(p);
        ExprNode *node = toplevel(p);
        if (peek(p) != ')') {
            alg_free_node(node);
            p->idx = idx_bak;
            return NULL;
        }
        consume(p);
        return node;
    } else {
        return NULL;
    }
}

static ExprNode *power(Parser *p) {
    ExprNode *base = atom(p);
    if (base == NULL) return NULL;

    skip_ws(p);

    if (peek(p) == '^') {
        consume(p);
        ExprNode *exp = atom(p);
        if (p == NULL) {
            alg_free_node(base);
            return NULL;
        }
        ExprNode *new = malloc(sizeof(ExprNode));
        new->kind = EXPR_POWER;
        new->children[0] = base;
        new->children[1] = exp;
        return new;
    } else {
        return base;
    }
}

static ExprNode *unary(Parser *p) {
    skip_ws(p);
    if (peek(p) == '-') {
        ExprNode *sub = malloc(sizeof(ExprNode));
        ExprNode *zero = malloc(sizeof(ExprNode));

        zero->kind = EXPR_NUMBER;
        zero->value = .0;

        sub->kind = EXPR_SUBTRACT;
        sub->children[0] = zero;
        sub->children[1] = power(p);

        if (sub->children[1] == NULL) {
            free(sub);
            free(zero);
            return NULL;
        }
        return sub;
    }
    return power(p);
}

static ExprNode *multiplicative(Parser *p) {
    ExprNode *left = unary(p);
    if (left == NULL) return NULL;

    while (true) {
        skip_ws(p);
        ExprNode *right, *new;
        if ((right = atom(p)) != NULL) {
            // implicit multiplication e.g. 2A = 2*A
            new = malloc(sizeof(ExprNode));
            new->kind = EXPR_MULTIPLY;
            new->children[0] = left;
            new->children[1] = right;
            left = new;
        } else if (peek(p) == '*' || peek(p) == '/') {
            char type = consume(p);
            right = unary(p);
            new = malloc(sizeof(ExprNode));
            new->kind = type == '*' ? EXPR_MULTIPLY : EXPR_DIVIDE;
            new->children[0] = left;
            new->children[1] = right;
            left = new;
        } else {
            return left;
        }
    }
}

static ExprNode *additive(Parser *p) {
    ExprNode *left = multiplicative(p);
    if (left == NULL) return NULL;

    while (true) {
        skip_ws(p);
        ExprNode *right, *new;
        if (peek(p) == '+' || peek(p) == '-') {
            char type = consume(p);
            right = multiplicative(p);
            new = malloc(sizeof(ExprNode));
            new->kind = type == '+' ? EXPR_ADD : EXPR_SUBTRACT;
            new->children[0] = left;
            new->children[1] = right;
            left = new;
        } else {
            return left;
        }
    }
}

static ExprNode *toplevel(Parser *p) {
    return additive(p);
}

ExprNode *alg_parse_expr(const char *src) {
    Parser p = {.source = src, .idx = 0};
    return toplevel(&p);
}
