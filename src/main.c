#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>


bool isBuiltin(char *arg) {
    const char *validBuiltins[] = {"cd", "pwd", "echo", "exit", "type"};
    size_t builtinsCount = sizeof(validBuiltins) / sizeof(validBuiltins[0]);

    for (size_t i = 0; i < builtinsCount; i++) {
        if (strcmp(arg, validBuiltins[i]) == 0) {
            return true;
        }
    }

    return false;
}

bool inEnvVar(char *arg, char *execFilePath) {
    const char *pathEnv = getenv("PATH");
    if (!pathEnv) return false;

    char *dirs = strdup(pathEnv);
    char *dir = strtok(dirs, ":");

    while (dir != NULL) {
        snprintf(execFilePath, 1024, "%s/%s", dir, arg);

        struct stat fileInfo;
        if (stat(execFilePath, &fileInfo) == 0 && 
            S_ISDIR(fileInfo.st_mode) == 0 &&
            access(execFilePath, X_OK) == 0) {
            free(dirs);
            return true;
        }

        dir = strtok(NULL, ":");
    }

    free(dirs);

    return false;
}

int main(int argc, char *argv[]) {
    // Flush after every printf
    setbuf(stdout, NULL);

    while (true) {
        printf("$ ");

        char input[1024];
        if (fgets(input, sizeof(input), stdin) == NULL) break;
        input[strcspn(input, "\r\n")] = '\0';

        char *cmd = strtok(input, " ");
        if (cmd == NULL) continue;
        char *arg = strtok(NULL, "");

        if (strcmp(cmd, "exit") == 0) {
            break;
        } else if (strcmp(cmd, "echo") == 0) {
            printf("%s\n", arg ? arg : "");
        } else if (strcmp(cmd, "type") == 0) {
            if (arg == NULL) continue;
            char execFilePath[1024];

            if (isBuiltin(arg)) {
                printf("%s is a shell builtin\n", arg);
            } else if (inEnvVar(arg, execFilePath)) {
                printf("%s is %s\n", arg, execFilePath);
            } else {
                printf("%s: not found\n", arg);
            }
        } else {
            printf("%s: command not found\n", cmd);
        }
    }

    return 0;
}
