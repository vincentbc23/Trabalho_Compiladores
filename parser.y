%{
/*--------------------------- Includes & Externs ---------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Variáveis externas vindas do Flex (lexer) */
extern int yylex();
extern int yylineno;
extern int column_number;
extern char* yytext;
extern FILE *yyin;
extern FILE *yyout;
extern int yyleng;

typedef struct {
    char name[256];
    char type[7];
    int scope;
} Symbol;

Symbol table[1000];
int symbols = 0;
int current_scope = 0;
char current_type[7];
int semantic_errors = 0;

void insert(char *name);
int search(char *name);
void open_scope(void);
void close_scope(void);
void check_declared(char *name);
char get_type(char *name);
char arith_type(char a, char b);
void show_scope(void);
int assign_line;
int assign_column;

/* Função de erro exigida pelo Bison */
void yyerror(const char *s);

/* Quantidade de erros sintáticos encontrados */
int syntax_errors = 0;

%}

/* Valores que o lexer passa junto com o token */
%union {
    int ival;
    float fval;
    char *sval;
    struct{
        char type;
    } atributo;
}
%type <atributo> expr and_expr relop_expr add_expr mult_expr unary_expr factor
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
    TYPE { strcpy(current_type, $1); } id_list SEMI 
    | TYPE error SEMI { yyerrok; }
    ;

/* Lista de identificadores separados por vírgula */
id_list:
    ID                      { insert($1); }
    | id_list COMMA ID      { insert($3); }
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
    LBRACE { open_scope(); } declarations statements RBRACE { close_scope(); }
    ;

/* Atribuição */
assign_stmt:
    ID { check_declared($1); assign_line = yylineno; assign_column = column_number - yyleng; }
    ASSIGN expr SEMI {
        if (get_type($1) == 'i' && $4.type == 'f') {
            semantic_errors++;
            fprintf(yyout, "Semantic Error on line %d, column %d: cannot assign float to int variable '%s'\n",
                assign_line, assign_column, $1);
        }
    }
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
    READ LPAREN ID { check_declared($3); } RPAREN SEMI
    ;

/* Expressões: um nível por precedência, do menor para o maior */
/* OU lógico */
expr:
    expr OR and_expr                { $$.type = 'i'; }
    | and_expr
    ;

/* E lógico */
and_expr:
    and_expr AND relop_expr         { $$.type = 'i'; }
    | relop_expr
    ;

/* Relacionais */
relop_expr:
    relop_expr RELOP add_expr       { $$.type = 'i'; }
    | add_expr
    ;

/* Soma e subtração */
add_expr:
    add_expr PLUS mult_expr         { $$.type = arith_type($1.type, $3.type); }
    | add_expr MINUS mult_expr      { $$.type = arith_type($1.type, $3.type); }
    | mult_expr
    ;

/* Multiplicação, divisão e resto */
mult_expr:
    mult_expr MULT unary_expr       { $$.type = arith_type($1.type, $3.type); }
    | mult_expr DIV unary_expr      { $$.type = arith_type($1.type, $3.type); }
    | mult_expr MOD unary_expr      {
                                        if ($1.type == 'f' || $3.type == 'f') {
                                            semantic_errors++;
                                            fprintf(yyout, "Semantic Error on line %d, column %d: operator '%%' requires int operands\n",
                                                yylineno, column_number - yyleng);
                                            $$.type = 'e';
                                        } else {
                                            $$.type = arith_type($1.type, $3.type);
                                        }
                                    }
    | unary_expr
    ;

/* Unários (! e menos unário) */
unary_expr:
    NOT unary_expr                  { $$.type = 'i'; }
    | MINUS unary_expr             	{ $$.type = $2.type; }
    | factor
    ;

/* Parênteses, identificadores e números */
factor:
    LPAREN expr RPAREN      { $$.type = $2.type; }
    | ID                    { check_declared($1); $$.type = get_type($1);}
    | NUM_INT               { $$.type = 'i'; }
    | NUM_FLOAT             { $$.type = 'f'; }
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

/* Acha a primeira variável interna */
int search(char *name){
    for(int i = symbols - 1; i >= 0; i--){
        if(strcmp(table[i].name, name) == 0){
            return i;
        }
    }
    return -1;
}

/* Adiciona variável no escopo atual */
void insert(char *name){
    for(int i = symbols - 1; i >= 0 && table[i].scope == current_scope; i--){
        if(strcmp(table[i].name, name) == 0){
            semantic_errors++;
            fprintf(yyout, "Semantic Error on line %d, column %d: '%s' already declared in this scope\n",
                yylineno, column_number - yyleng, name);
            return;
        }
    }

    if(symbols == 1000 || strlen(name) >= 256){
        semantic_errors++;
        fprintf(yyout, "Symbol table limit on line %d, column %d: '%s'\n",
            yylineno, column_number - yyleng, name);
        return;
    }

    strcpy(table[symbols].name, name);
    strcpy(table[symbols].type, current_type);
    table[symbols].scope = current_scope;
    symbols++;
}

void open_scope(void){
    current_scope++;
}

void close_scope(void){
    show_scope();
    while(symbols > 0 && table[symbols - 1].scope == current_scope){
        symbols--;
    }
    current_scope--;
}

void check_declared(char *name){
    if(search(name) == -1){
        semantic_errors++;
        fprintf(yyout, "Semantic Error on line %d, column %d: '%s' not declared\n",
            yylineno, column_number - yyleng, name);
    }
}

char arith_type(char a, char b){
    if(a == 'e' || b == 'e') return 'e';  
    if(a == 'f' || b == 'f') return 'f';  
    return 'i';
}

char get_type(char *name){
    int i = search(name);
    if(i == -1) return 'e';
    return table[i].type[0];   
}

/* Exibe as variáveis do escopo atual */
void show_scope(void){
    if(symbols == 0 || table[symbols - 1].scope != current_scope) return;  /* escopo vazio */

    fprintf(yyout, "\nSymbol table (scope %d)\n", current_scope);
    fprintf(yyout, "Name | Type | Scope\n");
    for(int i = 0; i < symbols; i++){
        if(table[i].scope == current_scope){
            fprintf(yyout, "%s | %s | %d\n", table[i].name, table[i].type, table[i].scope);
        }
    }
}

int main(int argc, char *argv[]){
    yyin = fopen(argv[1], "r");
    yyout=stdout;

    /* Só mostra sucesso se não houve erro sintático */
    if (yyparse() == 0 && syntax_errors == 0) {
        fprintf(yyout, "Syntactic analysis completed successfully\n");
        if (semantic_errors == 0) {
            fprintf(yyout, "Semantic analysis completed successfully\n");
        }
    }
    while (current_scope > 0) close_scope();  
    show_scope();                             
    fclose(yyin);
    return 0;
}

