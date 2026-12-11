#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void checkType(char *command) {
    const char *validBuiltins[] = {"cd", "pwd", "echo", "exit", "type"};
    size_t builtinsCount = sizeof(validBuiltins) / sizeof(validBuiltins[0]);

    for (size_t i = 0; i < builtinsCount; i++) {
        if (strcmp(command, validBuiltins[i]) == 0) {
            printf("%s is a shell builtin\n", command);
            return;
        }
    }

    printf("%s: not found\n", command);
}

int main(int argc, char *argv[]) {
    // Flush after every printf
    setbuf(stdout, NULL);

    while (true) {
        printf("$ ");

        char input[1024];
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\r\n")] = '\0';

        if (strcmp(input, "exit") == 0) {
            break;
        } else if (strncmp(input, "echo ", 5) == 0) {
            printf("%s\n", input + 5);
        } else if (strncmp(input, "type ", 5) == 0) {
            checkType(input + 5);
        } else {
            printf("%s: command not found\n", input);
        }
    }

    return 0;
}
