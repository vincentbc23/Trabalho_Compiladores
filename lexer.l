%option noyywrap yylineno

%{ 
    /* Definições */
    #include<stdio.h>
    #include<string.h>
    #include<stdlib.h>
    #include "parser.tab.h"

    int column_number = 1;

    /* Tabela de símbolos */
    char tabela_simbolos[1000][256];
    int quantidade_simbolos = 0;

    void inserir_simbolo(char *lexema);
    void exibir_tabela_simbolos(void);

%}
    /* Definições de padrões */
digit [0-9]
letter [a-zA-Z]
int_number {digit}+
float_number {int_number}\.{digit}+
id {letter}+({letter}|{digit}|_)*
delim [ \t]
ws {delim}+
comment "//".*
multComment    "/*"([^*]|\*+[^*/])*\*+"/"
unclosedComment "/*"([^*]|\*+[^*/])*\**
other .
%%
%{
    /* Regras */
%}
    /* Números */
{int_number} { 
    yylval.ival = atoi(yytext);
    column_number+=yyleng; return NUM_INT;
}
{float_number} { 
    yylval.fval = atof(yytext);
    column_number+=yyleng; return NUM_FLOAT;
}

    /* Ignora os comentários */
{comment} { 

}
{multComment} {
    for (int i = 0; i < yyleng; i++) {
        if (yytext[i] == '\n') {
            column_number = 1;
        } else {
            column_number++;
        }
    }
}

    /* Quebras de linha e espaços */
\n { 
    column_number = 1; 
}
{ws} {
    column_number += yyleng; 
}

    /* Palavras reservadas */
"if" { 
    column_number+=yyleng; return IF;
}
"else" {
    column_number+=yyleng; return ELSE;
}
"while" {
    column_number+=yyleng; return WHILE;
}
"print" {
    column_number+=yyleng; return PRINT;
}
"read" {
    column_number+=yyleng; return READ;
}

    /* Tipos*/
"int"|"float" {
    yylval.sval = strdup(yytext);
    column_number+=yyleng; return TYPE;
}

    /* Identificadores */
{id} { 
    inserir_simbolo(yytext);
    yylval.sval = strdup(yytext);
    column_number+=yyleng; return ID;
}

    /* Operadores relacionais */
"<="|"!="|"<"|">="|">"|"==" { 
    yylval.sval = strdup(yytext);
    column_number+=yyleng; return RELOP;
}

    /* Pontuação */
";" { 
    column_number+=yyleng; return SEMI;
}
"," {
    column_number+=yyleng; return COMMA;
}
"(" {
    column_number+=yyleng; return LPAREN;
}
")" {
    column_number+=yyleng; return RPAREN;
}
"{" {
    column_number+=yyleng; return LBRACE;
}
"}" {
    column_number+=yyleng; return RBRACE;
}

    /* Operadores Lógicos */
"&&" { 
    column_number+=yyleng; return AND;
}
"||" {
    column_number+=yyleng; return OR;
}
"!" {
    column_number+=yyleng; return NOT;
}


    /* Operadores aritméticos */
"+" { 
    column_number+=yyleng; return PLUS;
}
"-" {
    column_number+=yyleng; return MINUS;
}
"*" {
    column_number+=yyleng; return MULT;
}
"/" {
    column_number+=yyleng; return DIV;
}
"%" {
    column_number+=yyleng; return MOD;
}

    /* Atribuição */
"=" {
    column_number+=yyleng; return ASSIGN;
}

    /* Erro léxico */
{unclosedComment} {
    int linha_inicio = yylineno;
    for (int i = 0; i < yyleng; i++) {
        if (yytext[i] == '\n') linha_inicio--;
    }
    fprintf(yyout, "Lexical error on line %d and column %d. Unclosed comment\n", linha_inicio, column_number);
}

"*/" {
    fprintf(yyout, "Lexical error on line %d and column %d. Unopened comment\n", yylineno, column_number);
    column_number+=yyleng;
}
{other} { 
    fprintf(yyout, "Lexical error on line %d and column %d. Input -> \"%s\"\n", yylineno, column_number, yytext);
    column_number+=yyleng;
}


%%
/* Insere um identificador na tabela de símbolos */
void inserir_simbolo(char *lexema){
    int i;
    for(i = 0; i < quantidade_simbolos; i++){
        if(strcmp(tabela_simbolos[i], lexema) == 0){

            return;
        }
    }

    if(quantidade_simbolos == 1000 || strlen(lexema) >= 256){
        fprintf(yyout, "Symbol table limit on line %d and column %d. Input -> \"%s\"\n", yylineno, column_number, lexema);
        return;
    }
    strcpy(tabela_simbolos[quantidade_simbolos], lexema);
    quantidade_simbolos++;
}

/* Exibe a tabela de símbolos */
void exibir_tabela_simbolos(void){
    int i;
    fprintf(yyout, "\nSymbol table\n");
    fprintf(yyout, "Index | Lexeme\n");
    for(i = 0; i < quantidade_simbolos; i++){
        fprintf(yyout, "%d | %s\n", i, tabela_simbolos[i]);
    }
}
