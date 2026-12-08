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
extern int lexical_errors;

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
char code[5000][1000];   
int code_lines = 0, temps = 1, labels = 1;
void insert(char *name);
int search(char *name);
void open_scope(void);
void close_scope(void);
void check_declared(char *name);
char get_type(char *name);
char arith_type(char a, char b);
void show_scope(void);
/* Guarda uma instrução do código intermediário */
#define gen(...) do { \
    if (code_lines < 5000 && semantic_errors == 0) \
        sprintf(code[code_lines++], __VA_ARGS__); \
    } while (0)
char *new_temp(void);
int new_label(void);
char *get_addr(char *name);
char *widen(char *addr, char from, char to);
char *gen_binary(char *op, char *a1, char t1, char *a2, char t2);
void show_code(void);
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
    char *sval;
    struct{
        char type;
        char *addr;
    } atributo;
}
%type <atributo> expr and_expr relop_expr add_expr mult_expr unary_expr factor
%type <ival> if_cond if_else while_begin while_cond
/*--------------------------- Declaração de Tokens ---------------------------*/
/* Palavras-chave */
%token IF ELSE WHILE PRINT READ
%token <sval> TYPE

/* Identificadores e Literais numéricos */
%token <sval> ID
%token <sval> NUM_INT
%token <sval> NUM_FLOAT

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
        char *value = widen($4.addr, $4.type, get_type($1));
        gen("%s = %s", get_addr($1), value);
    }
    ;

/* Condição do if: se for falsa, pula o corpo */
if_cond:
    IF LPAREN expr RPAREN       { $$ = new_label(); gen("ifFalse %s goto L%d", $3.addr, $$); }
    ;

/* Parte do if até o else */
if_else:
    if_cond matched_stmt ELSE   { $$ = new_label(); gen("goto L%d", $$); gen("L%d:", $1); }
    ;

/* Início do while: rótulo para onde o laço volta */
while_begin:
    WHILE                       { $$ = new_label(); gen("L%d:", $$); }
    ;

/* Condição do while: se for falsa, sai do laço */
while_cond:
    LPAREN expr RPAREN          { $$ = new_label(); gen("ifFalse %s goto L%d", $2.addr, $$); }
    ;

/* Comando casado */
matched_stmt:
    if_else matched_stmt                    { gen("L%d:", $1); }
    | while_begin while_cond matched_stmt   { gen("goto L%d", $1); gen("L%d:", $2); }
    | other_stmt
    ;

/* Comando aberto */
open_stmt:
    if_cond statement                       { gen("L%d:", $1); }
    | if_else open_stmt                     { gen("L%d:", $1); }
    | while_begin while_cond open_stmt      { gen("goto L%d", $1); gen("L%d:", $2); }
    ;


/* Funções de E/S */
print_stmt:
    PRINT LPAREN expr RPAREN SEMI                        { gen("print %s", $3.addr); }
    ;

/* O read só aceita identificador */
read_stmt:
    READ LPAREN ID { check_declared($3); } RPAREN SEMI   { gen("read %s", get_addr($3)); }
    ;

/* Expressões: um nível por precedência, do menor para o maior */
/* OU lógico */
expr:
    expr OR and_expr                { $$.type = 'i'; $$.addr = new_temp(); gen("%s = %s || %s", $$.addr, $1.addr, $3.addr); }
    | and_expr
    ;

/* E lógico */
and_expr:
    and_expr AND relop_expr         { $$.type = 'i'; $$.addr = new_temp(); gen("%s = %s && %s", $$.addr, $1.addr, $3.addr); }
    | relop_expr
    ;

/* Relacionais */
relop_expr:
    relop_expr RELOP add_expr       { $$.type = 'i'; $$.addr = gen_binary($2, $1.addr, $1.type, $3.addr, $3.type); }
    | add_expr
    ;

/* Soma e subtração */
add_expr:
    add_expr PLUS mult_expr         { $$.type = arith_type($1.type, $3.type); $$.addr = gen_binary("+", $1.addr, $1.type, $3.addr, $3.type); }
    | add_expr MINUS mult_expr      { $$.type = arith_type($1.type, $3.type); $$.addr = gen_binary("-", $1.addr, $1.type, $3.addr, $3.type); }
    | mult_expr
    ;

/* Multiplicação, divisão e resto */
mult_expr:
    mult_expr MULT unary_expr       { $$.type = arith_type($1.type, $3.type); $$.addr = gen_binary("*", $1.addr, $1.type, $3.addr, $3.type); }
    | mult_expr DIV unary_expr      { $$.type = arith_type($1.type, $3.type); $$.addr = gen_binary("/", $1.addr, $1.type, $3.addr, $3.type); }
    | mult_expr MOD unary_expr      {
                                        if ($1.type == 'f' || $3.type == 'f') {
                                            semantic_errors++;
                                            fprintf(yyout, "Semantic Error on line %d, column %d: operator '%%' requires int operands\n",
                                                yylineno, column_number - yyleng);
                                            $$.type = 'e';
                                            $$.addr = $1.addr;
                                        } else {
                                            $$.type = arith_type($1.type, $3.type);
                                            $$.addr = gen_binary("%", $1.addr, $1.type, $3.addr, $3.type);
                                        }
                                    }
    | unary_expr
    ;

/* Unários (! e menos unário) */
unary_expr:
    NOT unary_expr                  { $$.type = 'i'; $$.addr = new_temp(); gen("%s = not %s", $$.addr, $2.addr); }
    | MINUS unary_expr             	{ $$.type = $2.type; $$.addr = new_temp(); gen("%s = minus %s", $$.addr, $2.addr); }
    | factor
    ;

/* Parênteses, identificadores e números */
factor:
    LPAREN expr RPAREN              { $$.type = $2.type; $$.addr = $2.addr; }
    | ID                            { check_declared($1); $$.type = get_type($1); $$.addr = get_addr($1); }
    | NUM_INT                       { $$.type = 'i'; $$.addr = $1; }
    | NUM_FLOAT                     { $$.type = 'f'; $$.addr = $1; }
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
    if(symbols == 0 || table[symbols - 1].scope != current_scope) return;  

    fprintf(yyout, "\nSymbol table (scope %d)\n", current_scope);
    fprintf(yyout, "Name | Type | Scope\n");
    for(int i = 0; i < symbols; i++){
        if(table[i].scope == current_scope){
            fprintf(yyout, "%s | %s | %d\n", table[i].name, table[i].type, table[i].scope);
        }
    }
}

char *new_temp(void){
    char name[20];
    sprintf(name, "t%d", temps++);
    return strdup(name);
}

int new_label(void){ return labels++; }

/* x no escopo global, x.1 dentro de um bloco */
char *get_addr(char *name){
    char addr[300];
    int i = search(name);
    if(i == -1 || table[i].scope == 0) return name;
    sprintf(addr, "%s.%d", name, table[i].scope);
    return strdup(addr);
}

/* Converte int para float quando precisa */
char *widen(char *addr, char from, char to){
    if(from == 'i' && to == 'f'){
        char *temp = new_temp();
        gen("%s = (float) %s", temp, addr);
        return temp;
    }
    return addr;
}

char *gen_binary(char *op, char *a1, char t1, char *a2, char t2){
    char type = arith_type(t1, t2);
    a1 = widen(a1, t1, type);
    a2 = widen(a2, t2, type);
    char *temp = new_temp();
    gen("%s = %s %s %s", temp, a1, op, a2);
    return temp;
}

/* Exibe o código de três endereços */
void show_code(void){
    fprintf(yyout, "\nIntermediate code\n");
    for(int i = 0; i < code_lines; i++){
        fprintf(yyout, "%s\n", code[i]);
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
    if (lexical_errors == 0 && syntax_errors == 0 && semantic_errors == 0) {
        show_code();
    }                             
    fclose(yyin);
    return 0;
}

