%{
#include <stdio.h>
%}

%%
[A-Z]+      { printf("Valid Capital String: %s\n", yytext); }
[A-Za-z0-9]+  { printf("Not a Capital String: %s\n", yytext); }
\n          { }
.           { }
%%

int main() {
    yylex();
    return 0;
}

int yywrap() {
    return 1;
}
