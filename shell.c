#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_LINE_LENGTH 512
#define MAX_ARGS        128
#define DELIMITER       ";"

void trimWhitespace(char *str);
void executeCommand(char *command);
void handleLine(char *line);
void startInteractiveMode(void);
void startBatchMode(const char *batchFile);

int main(int argc, char *argv[]) {
    if (argc > 2) {
        fprintf(stderr, "Usage: %s [batchfile]\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (argc == 2) {
        startBatchMode(argv[1]);
    } else {
        startInteractiveMode();
    }

    return EXIT_SUCCESS;
}

void startInteractiveMode(void) {
    char line[MAX_LINE_LENGTH];

    while (1) {
        printf("shell> ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            putchar('\n');
            printf("Logout\n");
            break;
        }

        handleLine(line);
    }
}

void startBatchMode(const char *batchFile) {
    FILE *file = fopen(batchFile, "r");
    if (!file) {
        fprintf(stderr, "Error: Cannot open batch file '%s': %s\n",
                batchFile, strerror(errno));
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);           
        fflush(stdout);
        handleLine(line);
    }

    fclose(file);
}

void handleLine(char *line) {
    trimWhitespace(line);
    if (strlen(line) == 0) return;

    pid_t pids[MAX_ARGS];
    int pidCount = 0;

    char *command = strtok(line, DELIMITER);

    while (command != NULL) {
        trimWhitespace(command);

        if (strlen(command) == 0) {
            command = strtok(NULL, DELIMITER);
            continue;
        }

        if (strcmp(command, "quit") == 0) {
            for (int i = 0; i < pidCount; i++) {
                waitpid(pids[i], NULL, 0);
            }
            exit(EXIT_SUCCESS);
        }

        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
        } else if (pid == 0) {  
            executeCommand(command);
            exit(EXIT_FAILURE); 
        } else {                
            pids[pidCount++] = pid;
        }

        command = strtok(NULL, DELIMITER);
    }

    for (int i = 0; i < pidCount; i++) {
        waitpid(pids[i], NULL, 0);
    }
}

void executeCommand(char *command) {
    char *args[MAX_ARGS];
    int argCount = 0;

    char *token = strtok(command, " \t\n");
    while (token != NULL) {
        args[argCount++] = token;
        token = strtok(NULL, " \t\n");
    }
    args[argCount] = NULL;

    if (argCount == 0) return;

    execvp(args[0], args);

    fprintf(stderr, "Error: Command not found or execution failed: %s\n", args[0]);
    exit(EXIT_FAILURE);
}

void trimWhitespace(char *str) {
    char *start = str;
    char *end;

    while (*start == ' ' || *start == '\t' || *start == '\n') {
        start++;
    }

    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }

    end = str + strlen(str) - 1;
    while (end >= str && (*end == ' ' || *end == '\t' || *end == '\n')) {
        end--;
    }
    *(end + 1) = '\0';
}