#include <stdio.h>
#include <ctype.h>
#include <string.h>

char input[10000];   // full file content
int pos = 0;

// helper to get current char
char peek() {
    return input[pos];
}
// move forward
char get() {
    return input[pos++];
}

// check keyword
int isKeyword(char *word) {
    char *keywords[] = {"int", "float", "if", "else", "while", "return", "char"};
    for (int i = 0; i < 7; i++)
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    return 0;
}

int main() {
    FILE *fp;
    char filename[50];
    printf("Enter filename: ");
    scanf("%s", filename);

    fp = fopen(filename, "r");
    if (!fp) {
        printf("Cannot open file.\n");
        return 1;
    }

    // Read entire file into input[]
    int i = 0;
    char ch;
    while ((ch = fgetc(fp)) != EOF) {
        input[i++] = ch;
    }
    input[i] = '\0';
    fclose(fp);

    printf("\n---- TOKENS ----\n");

    while (peek() != '\0') {

        // Skip spaces
        if (isspace(peek())) {
            get();
            continue;
        }

        // IDENTIFIER / KEYWORD
        if (isalpha(peek()) || peek() == '_') {
            char buffer[100];
            int idx = 0;

            while (isalnum(peek()) || peek() == '_')
                buffer[idx++] = get();

            buffer[idx] = '\0';

            if (isKeyword(buffer))
                printf("<KEYWORD>\t%s\n", buffer);
            else
                printf("<IDENTIFIER>\t%s\n", buffer);

            continue;
        }

        // NUMBER
        if (isdigit(peek())) {
            char buffer[100];
            int idx = 0;

            while (isdigit(peek()))
                buffer[idx++] = get();

            buffer[idx] = '\0';
            printf("<NUMBER>\t%s\n", buffer);
            continue;
        }

        // SINGLE-LINE COMMENT //
        if (peek() == '/' && input[pos+1] == '/') {
            while (peek() != '\n' && peek() != '\0')
                get();

            printf("<COMMENT>\t//...\n");
            continue;
        }

        // MULTI-LINE COMMENT /* ... */
        if (peek() == '/' && input[pos+1] == '*') {
            get(); get(); // consume /*

            while (!(peek() == '*' && input[pos+1] == '/')) {
                if (peek() == '\0') break;
                get();
            }
            get(); get(); // consume */

            printf("<COMMENT>\t/*...*/\n");
            continue;
        }

        // DOUBLE OPERATORS == != <= >=
        if (strchr("=!<>", peek()) && input[pos+1] == '=') {
            printf("<OPERATOR>\t%c=\n", get());
            get(); // second =
            continue;
        }

        // SINGLE OPERATORS
        if (strchr("+-*/%", peek())) {
            printf("<OPERATOR>\t%c\n", get());
            continue;
        }

        // SYMBOLS
        if (strchr("(){}[],;", peek())) {
            printf("<SYMBOL>\t%c\n", get());
            continue;
        }

        // UNKNOWN
        printf("<UNKNOWN>\t%c\n", get());
    }

    return 0;
}
