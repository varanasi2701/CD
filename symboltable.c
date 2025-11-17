#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SIZE 20

struct Symbol {
    char name[20];
    char type[20];
    int address;
} table[SIZE];

int count = 0;

// Insert a symbol
void insert() {
    if (count == SIZE) {
        printf("Symbol Table Full!\n");
        return;
    }

    char name[20], type[20];
    int address;

    printf("Enter symbol name: ");
    scanf("%s", name);

    // Check if symbol already exists
    for (int i = 0; i < count; i++) {
        if (strcmp(table[i].name, name) == 0) {
            printf("Symbol already exists!\n");
            return;
        }
    }

    printf("Enter type: ");
    scanf("%s", type);

    printf("Enter address: ");
    scanf("%d", &address);

    strcpy(table[count].name, name);
    strcpy(table[count].type, type);
    table[count].address = address;

    count++;
    printf("Symbol inserted successfully!\n");
}

// Search a symbol
void search() {
    char name[20];
    printf("Enter symbol to search: ");
    scanf("%s", name);

    for (int i = 0; i < count; i++) {
        if (strcmp(table[i].name, name) == 0) {
            printf("Symbol Found:\n");
            printf("Name: %s\nType: %s\nAddress: %d\n",
                   table[i].name, table[i].type, table[i].address);
            return;
        }
    }
    printf("Symbol not found!\n");
}

// Display symbol table
void display() {
    if (count == 0) {
        printf("Symbol Table is Empty!\n");
        return;
    }

    printf("\n----- SYMBOL TABLE -----\n");
    printf("%-10s %-10s %-10s\n", "Name", "Type", "Address");
    printf("-------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-10s %-10s %-10d\n",
               table[i].name, table[i].type, table[i].address);
    }
    printf("-------------------------------\n\n");
}

int main() {
    int choice;

    while (1) {
        printf("----- SYMBOL TABLE MENU -----\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: insert(); break;
            case 2: search(); break;
            case 3: display(); break;
            case 4: exit(0);
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}
