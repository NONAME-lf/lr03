#include "ast.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

ASTNode *make_number_node(int v) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_NUMBER;
    n->value = v;
    return n;
}

ASTNode *make_ident_node(char *name) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_IDENT;
    n->name = strdup(name);
    return n;
}

ASTNode *make_binop_node(char op, ASTNode *l, ASTNode *r) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_BINOP;
    n->op = op;
    n->left = l;
    n->right = r;
    return n;
}

ASTNode *make_assign_node(char *name, ASTNode *expr) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_ASSIGN;
    n->name = strdup(name);
    n->right = expr;
    return n;
}

// Very small symbol table, fixed size
#define SYM_SIZE 128
static char *sym_names[SYM_SIZE];
static int sym_vals[SYM_SIZE];

static int sym_hash(const char *s) {
    unsigned long h = 5381;
    while (*s) h = ((h << 5) + h) + (unsigned char)*s++;
    return h % SYM_SIZE;
}

static void sym_set(const char *name, int val) {
    int i = sym_hash(name);
    for (int k = 0; k < SYM_SIZE; ++k) {
        int idx = (i + k) % SYM_SIZE;
        if (!sym_names[idx] || strcmp(sym_names[idx], name) == 0) {
            if (!sym_names[idx]) sym_names[idx] = strdup(name);
            sym_vals[idx] = val;
            return;
        }
    }
}

static int sym_get(const char *name) {
    int i = sym_hash(name);
    for (int k = 0; k < SYM_SIZE; ++k) {
        int idx = (i + k) % SYM_SIZE;
        if (!sym_names[idx]) return 0;
        if (strcmp(sym_names[idx], name) == 0) return sym_vals[idx];
    }
    return 0;
}

int eval_ast(ASTNode *node) {
    if (!node) return 0;
    switch (node->type) {
        case NODE_NUMBER: return node->value;
        case NODE_IDENT: return sym_get(node->name);
        case NODE_BINOP: {
            int l = eval_ast(node->left);
            int r = eval_ast(node->right);
            switch (node->op) {
                case '+': return l + r;
                case '-': return l - r;
                case '*': return l * r;
                case '/': return r ? l / r : 0;
            }
        }
        case NODE_ASSIGN: {
            int val = eval_ast(node->right);
            sym_set(node->name, val);
            return val;
        }
    }
    return 0;
}

// JSON output for AST (very small)
static void ast_write_json(FILE *f, ASTNode *n) {
    if (!n) { fprintf(f, "null"); return; }
    switch (n->type) {
        case NODE_NUMBER:
            fprintf(f, "{\"type\":\"number\",\"value\":%d}", n->value);
            break;
        case NODE_IDENT:
            fprintf(f, "{\"type\":\"ident\",\"name\":\"%s\"}", n->name);
            break;
        case NODE_BINOP:
            fprintf(f, "{\"type\":\"binop\",\"op\":\"%c\",\"left\":", n->op);
            ast_write_json(f, n->left);
            fprintf(f, ",\"right\":");
            ast_write_json(f, n->right);
            fprintf(f, "}");
            break;
        case NODE_ASSIGN:
            fprintf(f, "{\"type\":\"assign\",\"name\":\"%s\",\"expr\":", n->name);
            ast_write_json(f, n->right);
            fprintf(f, "}");
            break;
    }
}

void ast_to_json(ASTNode *node, const char *path) {
    FILE *f = fopen(path, "w");
    if (!f) return;
    ast_write_json(f, node);
    fclose(f);
}
