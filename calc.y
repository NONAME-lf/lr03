%{
#include <stdio.h>
#include <stdlib.h>
#include "src/ast.h"

extern int yylex(void);
extern FILE *yyin;
extern int yylineno;
void yyerror(const char *s) { fprintf(stderr, "error: %s at line %d\n", s, yylineno); }

ASTNode *root = NULL;
%}

%union {
    int intval;
    char *id;
    ASTNode *node;
}

%token <intval> NUMBER
%token <id> IDENT
%token PLUS MINUS MUL DIV LPAREN RPAREN SEMI ASSIGN
%type <node> expr stmt program

%left PLUS MINUS
%left MUL DIV

%%
program: /* empty */ { ; }
    | program stmt
    ;

stmt: IDENT ASSIGN expr SEMI    { $$ = make_assign_node($1, $3); root = $$; eval_ast(root); }
    | expr SEMI                  { $$ = $1; root = $$; /* evaluate expression but do not assign */ }
    ;

expr: NUMBER                    { $$ = make_number_node($1); }
    | IDENT                     { $$ = make_ident_node($1); }
    | expr PLUS expr            { $$ = make_binop_node('+', $1, $3); }
    | expr MINUS expr           { $$ = make_binop_node('-', $1, $3); }
    | expr MUL expr             { $$ = make_binop_node('*', $1, $3); }
    | expr DIV expr             { $$ = make_binop_node('/', $1, $3); }
    | LPAREN expr RPAREN        { $$ = $2; }
    ;

%%

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }
    FILE *f = fopen(argv[1], "r");
    if (!f) { perror("fopen"); return 1; }
    yyin = f;
    yyparse();
    if (root) {
        ast_to_json(root, "ast.json");
        int result = eval_ast(root);
        printf("Result: %d\n", result);
    }
    return 0;
}
