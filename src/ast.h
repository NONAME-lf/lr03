// Simple AST for arithmetic expressions and assignments
#ifndef AST_H
#define AST_H

#include <stdio.h>

typedef enum { NODE_NUMBER, NODE_IDENT, NODE_BINOP, NODE_ASSIGN } NodeType;

typedef struct ASTNode {
    NodeType type;
    int value; // for numbers
    char *name; // for identifiers
    char op; // for binop
    struct ASTNode *left;
    struct ASTNode *right;
} ASTNode;

ASTNode *make_number_node(int v);
ASTNode *make_ident_node(char *name);
ASTNode *make_binop_node(char op, ASTNode *l, ASTNode *r);
ASTNode *make_assign_node(char *name, ASTNode *expr);
int eval_ast(ASTNode *node);
void ast_to_json(ASTNode *node, const char *path);

#endif
