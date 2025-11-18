%{
#include <stdio.h>
%}

%option noyywrap

%%

"//"[^\n]*             { printf("comment: %s\n", yytext); }
[a-zA-Z_][a-zA-Z0-9_]* { printf("Identifier: %s\n", yytext); }
[0-9]+                 { printf("Number: %s\n", yytext); }
"=="|"!="|"<="|">="        { printf("Relational Operator: %s\n", yytext); }
[+\-/*=<>!]            { printf("operator: %s\n", yytext); }
[ \t\n]+               ;
.                      { printf("Unknown %s\n", yytext); }

%%

int main() {
    printf("Enter code:\n");
    yylex();
    return 0;
}