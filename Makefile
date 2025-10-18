CC = cc
FLEX = flex
BISON = bison
CFLAGS = -std=c11 -g -Wall

all: calc

calc: calc.tab.c lex.yy.c ast.o
	$(CC) $(CFLAGS) -o $@ calc.tab.c lex.yy.c ast.o

calc.tab.c calc.tab.h: calc.y
	$(BISON) -d calc.y

lex.yy.c: calc.l calc.tab.h
	$(FLEX) -o lex.yy.c calc.l

ast.o: src/ast.c src/ast.h
	$(CC) $(CFLAGS) -c src/ast.c -o ast.o

clean:
	rm -f calc calc.tab.c calc.tab.h lex.yy.c ast.o ast.json

test: all
	./calc sample.calc
