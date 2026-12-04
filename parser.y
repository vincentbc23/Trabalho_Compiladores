%{
/*--------------------------- Includes & Externs ---------------------------*/
#include <stdio.h>
#include <stdlib.h>

/* Variáveis externas vindas do Flex (lexer) */
extern int yylex();
extern int yylineno;
extern int column_number;
extern char* yytext;
extern FILE *yyin;
extern FILE *yyout;
extern int yyleng;

/* Função de erro exigida pelo Bison */
void yyerror(const char *s);

/* Quantidade de erros sintáticos encontrados */
int syntax_errors = 0;

/* Tabela de símbolos (definida no lexer) */
void exibir_tabela_simbolos(void);
%}

/* Valores que o lexer passa junto com o token */
%union {
    int ival;
    float fval;
    char *sval;
}

/*--------------------------- Declaração de Tokens ---------------------------*/
/* Palavras-chave */
%token IF ELSE WHILE PRINT READ
%token <sval> TYPE

/* Identificadores e Literais numéricos */
%token <sval> ID
%token <ival> NUM_INT
%token <fval> NUM_FLOAT

/* Operadores e Pontuação */
%token <sval> RELOP
%token PLUS MINUS MULT DIV MOD ASSIGN
%token AND OR NOT
%token SEMI COMMA LPAREN RPAREN LBRACE RBRACE

/*--------------------------- Regras da Gramática ----------------------------*/
%%

/* Um programa é formado por declarações seguidas de comandos */
program:
    declarations statements
    ;

/* Declarações de variáveis (permite vazio) */
declarations:
    declarations declaration
    | /* vazio */
    ;

/* Exemplo: int x, y; */
declaration:
    TYPE id_list SEMI
    ;

/* Lista de identificadores separados por vírgula */
id_list:
    ID
    | id_list COMMA ID
    ;

/* Lista de comandos (permite vazio) */
/* Recuperação de erro: descarta até o próximo ";" ou bloco */
statements:
    statements statement
    | statements error SEMI { yyerrok; }
    | statements error block_stmt { yyerrok; }
    | /* vazio */
    ;

/* Comando casado ou aberto (resolve o dangling else) */
statement:
    matched_stmt
    | open_stmt
    ;

/* Comandos simples */
other_stmt:
    assign_stmt
    | block_stmt
    | print_stmt
    | read_stmt
    ;

/* Bloco entre chaves, com declarações no início */
block_stmt:
    LBRACE declarations statements RBRACE
    ;

/* Atribuição */
assign_stmt:
    ID ASSIGN expr SEMI
    ;

/* Comando casado */
matched_stmt:
    IF LPAREN expr RPAREN matched_stmt ELSE matched_stmt
    | WHILE LPAREN expr RPAREN matched_stmt
    | other_stmt
    ;

/* Comando aberto */
open_stmt:
    IF LPAREN expr RPAREN statement
    | IF LPAREN expr RPAREN matched_stmt ELSE open_stmt
    | WHILE LPAREN expr RPAREN open_stmt
    ;

/* Funções de E/S */
print_stmt:
    PRINT LPAREN expr RPAREN SEMI
    ;

/* O read só aceita identificador */
read_stmt:
    READ LPAREN ID RPAREN SEMI
    ;

/* Expressões: um nível por precedência, do menor para o maior */
/* OU lógico */
expr:
    expr OR and_expr
    | and_expr
    ;

/* E lógico */
and_expr:
    and_expr AND relop_expr
    | relop_expr
    ;

/* Relacionais */
relop_expr:
    relop_expr RELOP add_expr
    | add_expr
    ;

/* Soma e subtração */
add_expr:
    add_expr PLUS mult_expr
    | add_expr MINUS mult_expr
    | mult_expr
    ;

/* Multiplicação, divisão e resto */
mult_expr:
    mult_expr MULT unary_expr
    | mult_expr DIV unary_expr
    | mult_expr MOD unary_expr
    | unary_expr
    ;

/* Unários (! e menos unário) */
unary_expr:
    NOT unary_expr
    | MINUS unary_expr
    | factor
    ;

/* Parênteses, identificadores e números */
factor:
    LPAREN expr RPAREN
    | ID
    | NUM_INT
    | NUM_FLOAT
    ;


%%
/*--------------------------- Funções Auxiliares ---------------------------*/

/* Reporta erro sintático com linha e coluna */
void yyerror(const char *s) {
    syntax_errors++;
    if (yytext[0] == '\0') {
        fprintf(yyout, "Syntax Error on line %d, column %d: %s (end of file)\n",
                yylineno, column_number, s);
    } else {
        fprintf(yyout, "Syntax Error on line %d, column %d: %s (near '%s')\n",
                yylineno, column_number - yyleng, s, yytext);
    }
}

int main(int argc, char *argv[]){
    yyin = fopen(argv[1], "r");
    yyout=stdout;

    /* Só mostra sucesso se não houve erro sintático */
    if (yyparse() == 0 && syntax_errors == 0) {
        fprintf(yyout, "Syntactic analysis completed successfully\n");
    }
    exibir_tabela_simbolos();
    fclose(yyin);
    return 0;
}