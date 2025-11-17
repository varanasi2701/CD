%{
int word_count = 0;
int line_count = 0;
%}

%%
[A-Za-z0-9_]+      { word_count++; }     // Count words
\n                 { line_count++; }     // Count lines
.                  { }                   // Ignore other characters
%%

int main() {
    yylex();
    printf("\nNumber of Words  = %d", word_count);
    printf("\nNumber of Lines  = %d\n", line_count);
    return 0;
}

int yywrap() {
    return 1;
}
