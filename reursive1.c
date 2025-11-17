#include <stdio.h>
#include <ctype.h>

char input[100];
int pos = 0;

// get current char
char peek() {
    return input[pos];
}

// consume char
void consume() {
    pos++;
}

// E -> T E'
int E();
int Eprime();
int T();
int Tprime();
int F();

// E -> T E'
int E() {
    if (!T()) return 0;
    return Eprime();
}

// E' -> + T E' | ε
int Eprime() {
    while (peek() == '+') {
        consume(); // +
        if (!T()) return 0;
    }
    return 1;
}

// T -> F T'
int T() {
    if (!F()) return 0;
    return Tprime();
}

// T' -> * F T' | ε
int Tprime() {
    while (peek() == '*') {
        consume(); // *
        if (!F()) return 0;
    }
    return 1;
}

// F -> (E) | id
int F() {
    if (peek() == '(') {
        consume(); // (
        if (!E()) return 0;
        if (peek() == ')') 
        {  
            consume(); 
            return 1; 
        }
        else return 0;
    }

    if (isalnum(peek())) {   // id
        while (isalnum(peek())) consume();
        return 1;
    }

    return 0;
}

int main() {
    printf("Enter expression: ");
    scanf("%s", input);

    if (E() && input[pos] == '\0')
        printf("ACCEPT\n");
    else
        printf("REJECT\n");

    return 0;
}
