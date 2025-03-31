#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void execute_command(char *input) {
    char command[8];
    strcpy(command, input);  // Copy command without size check
    if (strcmp(command, "reset") == 0) {
        printf("Device resetting...\n");
    } else if (strcmp(command, "status") == 0) {
        printf("Device status: OK\n");
    } else {
        printf("Unknown command: %s\n", command);
    }
}

int main() {
    char username[16];
    int *slots = malloc(sizeof(int) * 4);
    int slot;
    int value;  // Not initialized

    printf("Enter your username: ");
    gets(username);  // Unsafe input
    printf("Welcome, %s!\n", username);

    printf("Choose slot (0-3) to save your setting: ");
    scanf("%d", &slot);  // No bounds check
    slots[slot] = 42;

    free(slots);
    printf("Confirming: slot %d = %d\n", slot, slots[slot]);  // Use-after-free

    char input_buffer[32];
    printf("Enter command: ");
    scanf("%s", input_buffer);  // No length limit
    execute_command(input_buffer);

    if (value == 1) {
        printf("Special mode active!\n");  // value was never set
    }

    return 0;
}
