#ifndef ALG_H
#define ALG_H 1

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

typedef enum {
    EXPR_NUMBER,
    EXPR_VARIABLE,
    EXPR_ADD,
    EXPR_SUBTRACT,
    EXPR_MULTIPLY,
    EXPR_DIVIDE,
    EXPR_POWER,
} ExprKind;

typedef struct ExprNode {
    ExprKind kind;
    union {
        double value;
        char var;
        struct ExprNode *children[2];
    };
} ExprNode;

/// Recursively frees the node and all children.
void alg_free_node(ExprNode *);

/// Prints the expression in readable form to stdout.
void alg_print_node(ExprNode *);

/// Converts the expression in string form to a ExprNode.
ExprNode *alg_parse_expr(const char *);

/// Constructs a new tree by calculating partially
ExprNode *alg_calc_expr(ExprNode*);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // ALG_H
