%option noyywrap yylineno

%{ 
    /* Definições */
    #include<stdio.h>
    #include<string.h>
    #include<stdlib.h>
    #include "parser.tab.h"

    int column_number = 1;
    int lexical_errors = 0;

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
    yylval.sval = strdup(yytext);
    column_number+=yyleng; return NUM_INT;
}
{float_number} { 
    yylval.sval = strdup(yytext);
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
    lexical_errors++;
    fprintf(yyout, "Lexical error on line %d and column %d. Unclosed comment\n", linha_inicio, column_number);
}

"*/" {
    lexical_errors++;
    fprintf(yyout, "Lexical error on line %d and column %d. Unopened comment\n", yylineno, column_number);
    column_number+=yyleng;
}
{other} { 
    lexical_errors++;
    fprintf(yyout, "Lexical error on line %d and column %d. Input -> \"%s\"\n", yylineno, column_number, yytext);
    column_number+=yyleng;
}

