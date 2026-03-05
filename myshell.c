/*
 * Michael Amar 316429596
 * */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <limits.h>

#include <stdio.h>
#include <stdlib.h>

int history_number = 0; // // history counter
int process_id[101]; //the id of each process
char history_commands[101][101]; // declare storage for history
pid_t main_pid;



/*
  Function Declarations for builtin shell commands:
 */
int cd_command(char **args);

int history_command(char **args);

int exit_command(char **args);

/*
  List of builtin commands, followed by their corresponding functions.
 */
char *builtin_str[] = {
        "cd",
        "history",
        "exit"
};

int (*builtin_func[])(char **) = {
        &cd_command,
        &history_command,
        &exit_command
};

/*
 * This function pass the index of built in function.
 */
int lsh_num_builtins() {
    return sizeof(builtin_str) / sizeof(char *);
}

/*
 * This function implement cd command
 */
int cd_command(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "lsh: expected argument to \"cd\"\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("chdir failed");
        }
    }
    return 1;
}

/*
 * This function implement history command
 */
int history_command(char **args) {
    int i = 0;
    for (; i < history_number; i++) printf("%d %s\n", process_id[i] ,history_commands[i]);
    return 1;
}

/*
 * This function implement exit command
 */
int exit_command(char **args) {
    return 0;
}

#define LSH_TOK_BUFSIZE 1024
#define LSH_TOK_DELIM " \t\r\n\a"
/*
 * This function split the input to command and args
 */
char **lsh_split_line(char *line)
{
    int bufsize = LSH_TOK_BUFSIZE, position = 0;
    //Initialize memory space
    char **tokens = malloc(bufsize * sizeof(char*));
    char *token;

    //check if I got memory space
    if (!tokens) {
        fprintf(stderr, "lsh: allocation failed\n");
        exit(EXIT_FAILURE);
    }

    //split the line to tokens
    token = strtok(line, LSH_TOK_DELIM);
    while (token != NULL) {
        tokens[position] = token;
        position++;

        token = strtok(NULL, LSH_TOK_DELIM);
    }
    tokens[position] = NULL;
    return tokens;
}

/*
 * This function read the line that the user gave
 */
#define LSH_RL_BUFSIZE 1024
char *lsh_read_line(void)
{
    int bufsize = LSH_RL_BUFSIZE;
    int position = 0;
    //Initialize memory space
    char *buffer = malloc(sizeof(char) * bufsize);
    int c;

    //check if I got any memory space
    if (!buffer) {
        fprintf(stderr, "lsh: allocation failed\n");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Read a character
        c = getchar();

        // If we hit EOF, replace it with a null character and return.
        if (c == EOF || c == '\n') {
            buffer[position] = '\0';
            return buffer;
        } else {
            buffer[position] = c;
        }
        position++;
    }
}

/*
 * This function run the command that I didnt implement
 */
int lsh_launch(char **args) {
    pid_t pid;
    int status;

    //fork the process
    pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
           // perror(args[0]);
            perror("execvp failed");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        // Error forking
        perror("fork failed");
    } else {
        // Parent process
        do {
            waitpid(pid, &status, WUNTRACED);
            // distinguish the two cases, either the exit status or termination signal
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
    process_id[history_number] = pid;
    return 1;
}

/*
 * This function execute the command
 */
int lsh_execute(char **args, int main_pid) {
    //check if there is any command
    if (args[0] == NULL) {
        // An empty command was entered.
        return 1;
    }

    //check if I implement this command
    int i = 0;
    for (; i < lsh_num_builtins(); i++) {
        if (strcmp(args[0], builtin_str[i]) == 0) {
            process_id[history_number] = main_pid;
            return (*builtin_func[i])(args);
        }
    }

    return lsh_launch(args);
}

/*
 * This function run when the user put commands
 */
void lsh_loop(pid_t main_pid) {
    char *line;
    char **args;
    int status=1;
    //get the pid of the main process
    while(status){
        printf("$ ");
        fflush(stdout);
        //read the command
        line = lsh_read_line();
        strcpy(history_commands[history_number], line);
        history_number++;
        //split the line to command and args
        args = lsh_split_line(line);
        //execute the command
        status = lsh_execute(args, main_pid);

        free(line);
        free(args);
    };
}

/*
 * The main function.
 * Get the root from user/
 */
int main(int argc, char **argv) {
    //Here I learned how much args I get in the first run.
    //printf("%d\n",argc);

    // get my directory
    char cwd[PATH_MAX];
    char root[PATH_MAX];
    if (strcpy(cwd,getenv("PATH")) != NULL){
        //strcpy(root, cwd);
        //printf("Root is: %s\n", root);
        char destination[] = ":";
        // Add new root to the current root
        int i = 1;
        for (; i < argc; ++i) {
            //printf("my %d dir: %s\n", i ,cwd);
            //printf("%s\n",destination);
            strcat(cwd, destination);
            strcat(cwd, argv[i]);
        }
        //printf("%s\n", argv[1]);
    //printf("this is the path: %s\n", cwd);
    setenv("PATH", cwd, 1);
//    Here I checked if the environment change like it suppose to do
//    printf("Cwd is: %s\n", cwd);
//    char path[101];
//    printf("the new path %s:\n", getenv("PATH"));;
    } else {
        perror("getcwd failed");
        return 1;
    }

    main_pid = getpid();
    printf("pid num %d\n", main_pid);
    // Run command loop.
    lsh_loop(main_pid);

    // Perform any shutdown/cleanup.

    return EXIT_SUCCESS;
}