#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  while (true) {
    printf("$ ");
    
    char input[1024];
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\r\n")] = '\0';

    if (strcmp(input, "exit") == 0) break;

    if (strncmp(input, "echo ", 5) == 0) {
      printf("%s\n", input + 5);
      continue;
    }

    printf("%s: command not found\n", input);
  }

  return 0;
}
