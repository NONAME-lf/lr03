Arithmetic expression parser using Flex (lexer) and Bison (parser)

What is included

- Flex lexer: `calc.l`
- Bison grammar: `calc.y`
- AST implementation and evaluator: `src/ast.c`, `src/ast.h`
- Makefile to build `calc`
- `sample.calc` example input

Build & run

1. Install flex and bison (macOS: `brew install flex bison`)
2. Run `make`
3. Run `./calc sample.calc`

Output

- The program evaluates the last expression and prints `Result: <n>`.
- An `ast.json` file is written with a simple JSON representation of the AST.

Design and grading mapping

- Correct working project (2 points): The project builds and runs; lexer+parser+AST evaluate expressions.
- Answers on code (2 points): See the comments in `README` and code for how nodes are created and evaluated.
- Full C grammar (optional +2): This project uses a simplified arithmetic grammar. To get the extra points, expand `calc.y` to the C grammar (not included).
- Theory questions (up to +2): Short answers below.
- Semantics / code generation (+2): The evaluator implements semantics. Simple code generation could be added by emitting C code from AST.
- Codegen to target language (+2): Not included by default; can be added as a traversal producing C or assembly.
- AST visualization (+2): Not included; `ast.json` can be visualized in a browser using d3 or other tools.

Theory answers (short)

- LALR parser: Bison generates an LALR(1) parser which uses lookahead of one token and constructs parsing tables (action/goto). It reduces when a RHS of a production matches the top of the stack and shift when it reads a token.
- How yacc works: Yacc (or Bison) takes a grammar in BNF with actions and builds parsing tables via LR(1) item construction, but then merges compatible states to form LALR(1). It produces C source for a parser that uses a stack of states and semantic values. The parser reads tokens from the lexer and consults the action table to shift, reduce, accept, or error.
- Conflict resolution: shift-reduce conflicts occur when both shifting the next token and reducing by a production are possible. Bison resolves them using precedence and associativity declarations (%left, %right, %nonassoc) or a default strategy favoring shift. Reduce-reduce conflicts happen when two reductions are possible; these indicate ambiguity and must be resolved by rewriting grammar or using precedence. Bison prints warnings for conflicts and includes directives to inspect the parser states (.output file).

Notes and next steps

- To add C grammar, start from an existing C grammar for Bison (many open-source references) and integrate into this structure.
- To add visualization, a small HTML + JS that loads `ast.json` and renders recursively with d3 is straightforward.
