/*
 * A simple shell implementation
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main(int argc, char **argv) {
    char *line = NULL, **argz;
    pid_t pid, wpid;
    size_t bufsize = 0;
    ssize_t nread;

    while(1){
        // 1. Print a prompt
        printf("$ ");
        fflush(stdout);
        
        // 2. Read a line from the terminal
        nread = getline(&line, &bufsize, stdin);
        
        // Check if getline failed (EOF or error)
        if(nread == -1) {
            printf("\n");
            break;
        }

        // 3. Trim the newline character
        if(nread > 0 && line[nread-1] == '\n') {
            line[nread-1] = '\0';
        }
        
        // Skip empty lines
        if(strlen(line) == 0) {
            continue;
        }
        
        // Check for exit command
        if(strcmp(line, "exit") == 0) {
            break;
        }

        // 4. Fork a child process
        pid = fork();
        
        if(pid == 0) { // Child process
            // 5. Create argument vector
            argz = malloc(2 * sizeof(char*));
            argz[0] = line;
            argz[1] = NULL;
            
            // 6. Execute the command
            if(execv(line, argz) == -1) {
                perror("nsh");
                free(argz);
                exit(EXIT_FAILURE);
            }
            
        } else if(pid > 0) { // Parent process
            // Wait for child to complete
            wpid = waitpid(pid, NULL, 0);
            
        } else {
            // Fork failed
            perror("fork");
        }
    }
    
    // Clean up
    free(line);
    
    return 0;
}
