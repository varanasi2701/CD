#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define NPROD 6

// Grammar productions
char prod[NPROD][20] = {
    "E=E+T",
    "E=T",
    "T=T*F",
    "T=F",
    "F=(E)",
    "F=i"
};

char firstSet[20];
int firstIndex = 0;

// Add terminal to FIRST set (no duplicates)
void add(char c) {
    for (int i = 0; i < firstIndex; i++)
        if (firstSet[i] == c) return;
    firstSet[firstIndex++] = c;
}

// FIRST function
void FIRST(char symbol) {
    for (int i = 0; i < NPROD; i++) {

        // Check productions with LHS = symbol
        if (prod[i][0] == symbol) {
            char rhs = prod[i][2];

            // Avoid infinite left recursion
            if (rhs == symbol) continue;

            if (!isupper(rhs)) {
                // terminal: add directly
                add(rhs);
            } else {
                // non-terminal: recurse
                FIRST(rhs);
            }
        }
    }
}

int main() {
    printf("Grammar:\n");
    for (int i = 0; i < NPROD; i++)
        printf("%s\n", prod[i]);

    // FIRST(E)
    firstIndex = 0;
    FIRST('E');
    printf("\nFIRST(E) = { ");
    for (int i = 0; i < firstIndex; i++)
        printf("%c ", firstSet[i]);
    printf("}\n");

    // FIRST(T)
    firstIndex = 0;
    FIRST('T');
    printf("FIRST(T) = { ");
    for (int i = 0; i < firstIndex; i++)
        printf("%c ", firstSet[i]);
    printf("}\n");

    // FIRST(F)
    firstIndex = 0;
    FIRST('F');
    printf("FIRST(F) = { ");
    for (int i = 0; i < firstIndex; i++)
        printf("%c ", firstSet[i]);
    printf("}\n");

    return 0;
}
