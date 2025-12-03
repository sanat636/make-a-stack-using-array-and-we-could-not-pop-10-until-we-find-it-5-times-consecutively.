#include <stdio.h>
#define MAX 100

int stack[MAX];
int top = -1;

// Function to push element
void push(int val) {
    if (top == MAX - 1) {
        printf("Stack Overflow!\n");
        return;
    }
    stack[++top] = val;
    printf("%d pushed to stack.\n", val);
}

// Function to display stack
void display() {
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack elements (top to bottom):\n");
    for (int i = top; i >= 0; i--) {
        printf("%d ", stack[i]);
    }
    printf("\n");
}

// Special pop function
void popSpecial() {
    if (top == -1) {
        printf("Stack Underflow!\n");
        return;
    }

    // Count how many 10s exist in stack
    int count10 = 0;
    for (int i = 0; i <= top; i++) {
        if (stack[i] == 10) {
            count10++;
        }
    }

    if (count10 < 5) {
        printf("Not enough 10s to pop (need 5).\n");
        return;
    }

    // Check if top 5 are consecutive 10s
    int consecutive = 1;
    if (top >= 4) {
        consecutive = 1;
        for (int i = 0; i < 5; i++) {
            if (stack[top - i] != 10) {
                consecutive = 0;
                break;
            }
        }
    } else {
        consecutive = 0;
    }

    if (!consecutive) {
        // Rearrange: bring 5 tens to top
        int newTop = -1;
        int tensPlaced = 0;

        // Copy stack but move 5 tens to top
        for (int i = 0; i <= top; i++) {
            if (stack[i] != 10) {
                stack[++newTop] = stack[i];
            }
        }
        // Place 5 tens at top
        for (int i = 0; i < 5; i++) {
            stack[++newTop] = 10;
        }
        top = newTop;
        printf("Rearranged stack to make 5 consecutive 10s at top.\n");
    }

    // Pop 5 tens
    printf("Popping 5 consecutive 10s:\n");
    for (int i = 0; i < 5; i++) {
        printf("%d popped.\n", stack[top--]);
    }
}

int main() {
    int choice, val;
    while (1) {
        printf("\n--- Stack Menu ---\n");
        printf("1. Push\n2. Pop Special (for 10)\n3. Display\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to push: ");
                scanf("%d", &val);
                push(val);
                break;
            case 2:
                popSpecial();
                break;
            case 3:
                display();
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
