#include <stdio.h>
#include <ctype.h>

char input[100];
int pos = 0;

char peek() { return input[pos]; }
void consume() { pos++; }

// Forward declarations
int S();
int L();
int Lprime();

// S → ( L ) | a
int S() {
    if (peek() == 'a') {
        consume();
        return 1;
    }
    if (peek() == '(') {
        consume();    // (
        if (!L()) return 0;
        if (peek() == ')') {
            consume();
            return 1;
        }
        return 0;
    }
    return 0;
}

// L → S L'
int L() {
    if (!S()) return 0;
    return Lprime();
}

// L' → , S L' | ε
int Lprime() {
    while (peek() == ',') {
        consume();    // ,
        if (!S()) return 0;
    }
    return 1;   // epsilon
}

int main() {
    printf("Enter string: ");
    scanf("%s", input);

    if (S() && input[pos] == '\0')
        printf("ACCEPT\n");
    else
        printf("REJECT\n");

    return 0;
}
