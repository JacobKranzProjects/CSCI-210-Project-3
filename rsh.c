#include <stdio.h>
#include <stdlib.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>

#define N 12

extern char **environ;

char *allowed[N] = {"cp","touch","mkdir","ls","pwd","cat","grep","chmod","diff","cd","exit","help"};

int isAllowed(const char*cmd) {
	for (int i = 0; i < N; i++) {
		if (strcmp(cmd, allowed[i]) == 0) {
			return 1;
		}
	}
	return 0;
}

int main() {
	pid_t pid;
	char line[256];
	char line_copy[256];
	char *token;
	char *argv[21];  // 20 args plus null char
	int argc;
	int status;

	while (1) {
		fprintf(stderr,"rsh>");

		if (fgets(line, 256, stdin) == NULL) continue;

		if (strcmp(line, "\n") == 0) continue;

		line[strlen(line)-1] = '\0';

		// making tokens
		strcpy(line_copy, line);
		argc = 0;
		token = strtok(line_copy, " ");
		
		while (token != NULL && argc < 20) {
			argv[argc] = token;
			argc++;
			token = strtok(NULL, " ");
		}
		
		argv[argc] = NULL;

		// check if cmd is valid
		if (argc == 0) continue;

		if (!isAllowed(argv[0])) {
			printf("NOT ALLOWED!\n");
			continue;
		}

		if (strcmp(argv[0], "cd") == 0) {
			if (argc > 2) {
				printf("-rsh: cd: too many arguments\n");
			} else if (argc == 2) {
				if (chdir(argv[1]) != 0) {
					perror("cd failed");
				}
			}
			continue;
		}

		if (strcmp(argv[0], "exit") == 0) {
			return 0;
		}

		if (strcmp(argv[0], "help") == 0) {
			printf("The allowed commands are:\n");
			printf("1: cp\n");
			printf("2: touch\n");
			printf("3: mkdir\n");
			printf("4: ls\n");
			printf("5: pwd\n");
			printf("6: cat\n");
			printf("7: grep\n");
			printf("8: chmod\n");
			printf("9: diff\n");
			printf("10: cd\n");
			printf("11: exit\n");
			printf("12: help\n");
			continue;
		}

		// run cmds
		posix_spawnattr_t attr;
		posix_spawnattr_init(&attr);

		if (posix_spawnp(&pid, argv[0], NULL, &attr, argv, environ) != 0) {
			perror("spawn failed");
		} else {
			if (waitpid(pid, &status, 0) == -1) {
				perror("waitpid failed");
			}
		}

		posix_spawnattr_destroy(&attr);
	}
	return 0;
}
