#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int stack[MAX];
int top = -1;

// push
void push(int value) {
    if (top == MAX - 1) {
        printf("Stack Overflow! Cannot allocate more memory.\n");
        return;
    }
    stack[++top] = value;
    printf("PUSHED: %d\n", value);
}

// pop
void pop() {
    if (top == -1) {
        printf("Stack Underflow! Nothing to pop.\n");
        return;
    }
    printf("POPPED: %d\n", stack[top--]);
}

// display
void display() {
    int i;

    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }


    for (i = top; i >= 0; i--)
        printf("%d ", stack[i]);
    printf("\n");
}

int main() {
    int choice, value;

    while (1) {
        printf("\n--- STACK MENU ---\n");
        printf("1. PUSH (Allocate)\n");
        printf("2. POP (Deallocate)\n");
        printf("3. DISPLAY\n");
        printf("4. EXIT\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to PUSH: ");
                scanf("%d", &value);
                push(value);
                break;

            case 2:
                pop();
                break;

            case 3:
                display();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}